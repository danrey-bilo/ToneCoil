#include "LocalAudioStore.h"
#include "core/audio/LocalAudioId.h"
#include "core/audio/NamMode.h"
#include "NamRuntime.h"
#include "ImpulseResampling.h"
#include "LevelProbe.h"
#include "ImpulseTail.h"
#include "infrastructure/storage/StorePaths.h"
#include "infrastructure/storage/CancellableInput.h"
#include "infrastructure/storage/LibraryLock.h"
#include <juce_cryptography/juce_cryptography.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_dsp/juce_dsp.h>
#include <cmath>
#include <limits>

namespace tonecoil::localAudio {
namespace {
using namespace juce;
using store::stopRequested;
constexpr int maxModelBytes = 16 * 1024 * 1024;

void checkSize(int64 bytes, bool nam)
{
    if (nam && (bytes <= 0 || bytes > maxModelBytes))
        throw std::runtime_error("Select a NAM file up to 16 MiB");
    if (!nam && bytes <= 0) throw std::runtime_error("Invalid or truncated WAV header");
    if (!nam && static_cast<std::uint64_t>(bytes) > GraphBudget::limit)
        throw std::runtime_error("This impulse needs more memory than the audio engine can allocate");
}
String hash(const MemoryBlock& data) { return SHA256(data).toHexString(); }
std::span<const unsigned char> spanOf(const MemoryBlock& data)
{
    return {static_cast<const unsigned char*>(data.getData()),data.getSize()};
}
MemoryBlock readBytes(const File& file, const std::atomic<bool>* cancelled)
{
    FileInputStream stream(file);
    if (!stream.openedOk()) throw std::runtime_error("Could not open the local audio file");
    const auto bytes = stream.getTotalLength();
    checkSize(bytes, file.hasFileExtension("nam"));
    MemoryBlock data;
    store::CancellableInput input(stream, cancelled);
    input.readIntoMemoryBlock(data, static_cast<int>(bytes) + 1);
    if (stopRequested(cancelled)) return {};
    if (data.getSize()!=static_cast<size_t>(bytes) || stream.getTotalLength() != bytes)
        throw std::runtime_error("Local audio file changed while reading");
    return data;
}
struct Impulse {
    AudioBuffer<float> samples;
    double rate;
};
// Check storage for the early reflections, partition history and source
// samples before allocating the decoded WAV, regardless of its sample rate.
std::uint64_t impulseBytes(std::uint64_t frames, unsigned kernels, unsigned channels, int block)
{
    auto bytes = (kernels * frames + channels * (block + Early::head)) * sizeof(float);
    impulseRanges(frames, block, [&]<class Tail>(std::uint64_t end) {
        bytes += Tail::storage(end, kernels, channels);
    });
    return bytes;
}
void checkSamples(const AudioBuffer<float>& samples)
{
    for (int c = 0; c < samples.getNumChannels(); ++c) {
        const auto* begin = samples.getReadPointer(c);
        if (!std::all_of(begin, begin + samples.getNumSamples(), [](float x) { return std::isfinite(x); }))
            throw std::runtime_error("Impulse contains non-finite samples");
    }
}

Impulse decodeWave(const MemoryBlock& data)
{
    const auto bytes=spanOf(data);
    auto tag=[&](size_t i,const char* value){return std::memcmp(bytes.data()+i,value,4)==0;};
    auto length=[&](size_t i){return static_cast<size_t>(ByteOrder::littleEndianInt(bytes.data()+i));};
    if (bytes.size()<12 || !tag(0,"RIFF") || !tag(8,"WAVE") || length(4)>bytes.size()-8)
        throw std::runtime_error("Invalid or truncated WAV header");
    const size_t end=length(4)+8;
    const auto nextChunkFits = [&](size_t at) {
        return at == end || (end - at >= 8 && length(at + 4) <= end - at - 8 &&
            std::all_of(bytes.begin() + at, bytes.begin() + at + 4, [](unsigned char ch){ return ch >= 32 && ch <= 126; }));
    };
    std::span<const unsigned char> formatChunk, samplesChunk;
    for(size_t pos=12;pos<end;) {
        if (end-pos<8 || length(pos+4)>end-pos-8) throw std::runtime_error("Truncated WAV chunk");
        const auto size=length(pos+4);
        if (tag(pos,"fmt ")) {
            if (!formatChunk.empty() || size<16 || size>64) throw std::runtime_error("Invalid WAV format chunk");
            formatChunk=bytes.subspan(pos+8,size);
        }
        if (tag(pos,"data")) {
            if (!samplesChunk.empty() || size==0) throw std::runtime_error("Invalid WAV sample data");
            samplesChunk=bytes.subspan(pos+8,size);
        }
        pos += 8 + size;
        // Some recorders place metadata directly after an odd-sized PCM24 data chunk.
        // Prefer normal RIFF padding, accepting an unpadded next chunk only if it fits.
        if (size % 2 && pos < end && (nextChunkFits(pos + 1) || !nextChunkFits(pos))) ++pos;
    }
    if (formatChunk.empty() || samplesChunk.empty()) throw std::runtime_error("Missing WAV format or sample data");
    // Cabinet processing only needs the format and the samples. Skip arbitrary cue
    // points, broadcast metadata and images before invoking the decoder.
    MemoryOutputStream wave;
    wave.write("RIFF",4);
    const auto padded=[](size_t n){return n+(n%2);};
    wave.writeInt(static_cast<int>(20+padded(formatChunk.size())+padded(samplesChunk.size())));
    wave.write("WAVE",4);
    auto writeChunk=[&](const char* id, std::span<const unsigned char> contents){
        wave.write(id,4);
        wave.writeInt(static_cast<int>(contents.size()));
        wave.write(contents.data(),contents.size());
        if (contents.size()%2) wave.writeByte(0);
    };
    writeChunk("fmt ",formatChunk);
    writeChunk("data",samplesChunk);
    WavAudioFormat format;
    std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(
        new MemoryInputStream(wave.getData(),wave.getDataSize(),false),true));
    if (!reader || (reader->numChannels!=1 && reader->numChannels!=2 && reader->numChannels!=4) || reader->sampleRate<8000
        || reader->sampleRate>192000 || reader->lengthInSamples<1)
        throw std::runtime_error("Select a 1, 2 or 4 channel WAV impulse at 8-192 kHz");
    const auto frames = static_cast<std::uint64_t>(reader->lengthInSamples);
    if (frames > std::numeric_limits<int>::max()
        || impulseBytes(frames, reader->numChannels, 2, probe::block) > GraphBudget::limit)
        throw std::runtime_error("This impulse needs more memory than the audio engine can allocate");
    Impulse ir{AudioBuffer<float>(static_cast<int>(reader->numChannels),static_cast<int>(reader->lengthInSamples)),reader->sampleRate};
    if (!reader->read(&ir.samples,0,ir.samples.getNumSamples(),0,true,true))
        throw std::runtime_error("WAV samples could not be read");
    checkSamples(ir.samples);
    return ir;
}
class IrRender final : public LocalRender {
public:
    IrRender(Impulse ir, double hostRate, int block, int channels, ChannelProcessing placement) : sourceRate(ir.rate)
    {
        int length = ir.samples.getNumSamples();
        if (channels == 2 && (placement == ChannelProcessing::mono ||
                              placement == ChannelProcessing::left || placement == ChannelProcessing::right)) {
            // ModuleInstance supplies the same input to both lanes and keeps
            // just one output. Fold its two paths once, before resampling.
            wetLane = placement == ChannelProcessing::right ? 1 : 0;
            channels = 1;
            if (ir.samples.getNumChannels() > 1) {
                AudioBuffer<float> selected(1, length);
                selected.copyFrom(0, 0, ir.samples, wetLane, 0, length);
                if (ir.samples.getNumChannels() == 4) {
                    selected.addFrom(0, 0, ir.samples, wetLane + 2, 0, length);
                    checkSamples(selected);
                }
                ir.samples = std::move(selected);
            }
        } else if (ir.samples.getNumChannels() == 4 && channels == 1) {
            // A physical mono bus receives the average of both stereo outputs.
            AudioBuffer<float> mono(1, length);
            mono.clear();
            for (int c = 0; c < 4; ++c) mono.addFrom(0, 0, ir.samples, c, 0, length, 0.5f);
            checkSamples(mono);
            ir.samples = std::move(mono);
        }
        const auto frames = static_cast<std::uint64_t>(std::ceil(length * hostRate / sourceRate));
        bytes = impulseBytes(frames, ir.samples.getNumChannels(), channels, block);
        if (frames > std::numeric_limits<int>::max() || bytes > GraphBudget::limit)
            throw std::runtime_error("This impulse needs more memory than the audio engine can allocate");
        length = static_cast<int>(frames);
        if (sourceRate != hostRate)
            ir.samples = resampleImpulse(ir.samples, sourceRate, hostRate, length);
        seconds = length / hostRate;

        // Drain both the last transform and its overlap before sleeping.
        drain = length;
        impulseRanges(frames, block, [&]<class Tail>(std::uint64_t end) {
            tails.push_back(std::make_unique<Tail>(ir.samples, channels, static_cast<int>(end)));
            drain = length + Tail::head;
        });
        ir.samples.setSize(ir.samples.getNumChannels(), std::min(length, Early::head), true);
        taps = std::move(ir.samples);
        wet.setSize(channels, block + Early::head);
        wet.clear();
    }

    void process(float* const* channels, int count, int frames) override
    {
        if (wetLane >= 0) {
            channels += wetLane;
            count = 1;
        }
        bool silent = true;
        for (int c = 0; c < count && silent; ++c)
            silent = std::all_of(channels[c], channels[c] + frames, [](float x) { return x == 0.f; });
        if (silent && remaining == 0) return;
        remaining = silent ? std::max(0, remaining - frames) : drain;

        dsp::AudioBlock<float> audio(channels, static_cast<size_t>(count), static_cast<size_t>(frames));
        const int block = wet.getNumSamples() - Early::head;
        for (int start = 0; start < frames; start += block) {
            const int n = std::min(frames - start, block);
            auto input = audio.getSubBlock(start, n);
            for (auto& tail : tails) tail->process(input, wet);
            if (!silent) {
                for (int c = 0; c < count; ++c) {
                    // True stereo WAV order is LL, LR, RL, RR.
                    const auto* samples = input.getChannelPointer(c);
                    if (taps.getNumChannels() == 4) {
                        convolve(samples, n, 2 * c, 0);
                        convolve(samples, n, 2 * c + 1, 1);
                    } else {
                        convolve(samples, n, taps.getNumChannels() == 1 ? 0 : c, c);
                    }
                }
            }
            for (int c = 0; c < count; ++c) {
                auto* out = wet.getWritePointer(c);
                std::copy_n(out, n, input.getChannelPointer(c));
                std::memmove(out, out + n, Early::head * sizeof(float));
                std::fill_n(out + Early::head, n, 0.f);
            }
        }
    }
    double tail() const noexcept override { return seconds; }
    void describe(SlotOptions& options) const override { options.sourceSampleRate = sourceRate; }
    std::uint64_t estimatedBytes() const noexcept override { return bytes; }
private:
    std::uint64_t bytes = 0;
    const double sourceRate;
    int wetLane = -1;
    void convolve(const float* samples, int n, int kernel, int channel) noexcept
    {
        const auto* filter = taps.getReadPointer(kernel);
        auto* out = wet.getWritePointer(channel);
        for (int i = 0; i < n; ++i)
            if (samples[i] != 0.f)
                FloatVectorOperations::addWithMultiply(out + i, filter, samples[i], taps.getNumSamples());
    }

    AudioBuffer<float> taps, wet;
    std::vector<std::unique_ptr<ImpulseTail>> tails;
    int drain = 0, remaining = 0;
    double seconds = 0.;
};
File payload(const File& dir,bool nam) { return dir.getChildFile(nam ? "model.nam" : "impulse.wav"); }
bool writeSnapshot(const File& file, const MemoryBlock& bytes, const std::atomic<bool>* cancelled)
{
    MemoryInputStream stream(bytes,false);
    return store::writeNew(file, stream, static_cast<int64>(bytes.getSize()), cancelled);
}

ImpulsePreview previewOf(const Impulse& ir)
{
    ImpulsePreview preview;
    preview.channels = ir.samples.getNumChannels();
    const auto length = ir.samples.getNumSamples();
    preview.seconds = length / ir.rate;
    const double peak = ir.samples.getMagnitude(0, length);
    if (peak == 0.) return preview;
    // Expand the early reflections and compress the decay into the same display.
    int from = 0;
    const int count = static_cast<int>(preview.peaks.size());
    for (int i = 1; i <= count; ++i) {
        const int to = static_cast<int>(static_cast<int64>(length) * i * i / (count * count));
        if (to == from) continue;
        const double magnitude = ir.samples.getMagnitude(from, to - from);
        preview.peaks[i - 1] = static_cast<unsigned char>(std::lround(255. * std::sqrt(magnitude / peak)));
        from = to;
    }
    return preview;
}

// Keep the measurement and thumbnail with the content-addressed copy, so a
// library scan never has to open a WAV or instantiate a network.
constexpr auto levelFile = "levels-v1.bin";

bool saveLevels(const File& directory, const LocalLevels& levels, const ImpulsePreview& ir,
                const std::atomic<bool>* cancelled)
{
    MemoryOutputStream data;
    data.writeDouble(levels.fullDb);
    if (levels.dual) data.writeDouble(levels.liteDb);
    if (ir.channels) {
        data.writeByte(static_cast<char>(ir.channels));
        data.writeDouble(ir.seconds);
        data.write(ir.peaks.data(), ir.peaks.size());
    }
    const auto temp = directory.getChildFile(".levels-" + Uuid().toString());
    const bool saved = writeSnapshot(temp, data.getMemoryBlock(), cancelled)
        && !stopRequested(cancelled) && store::publish(temp, directory.getChildFile(levelFile), true);
    if (!saved) temp.deleteFile();
    return saved;
}

void readLevels(const File& directory, store::PathPins& pins, InstalledEffect& item)
{
    const auto file = directory.getChildFile(levelFile);
    if (!pins.binary(file)) return;
    FileInputStream stream(file);
    if (!stream.openedOk()) return;
    const auto size = stream.getTotalLength();
    const bool neural = item.type == InstalledEffect::Type::neural;
    const bool dual = neural && size == 16;
    ImpulsePreview ir;
    if (neural ? (size != 8 && !dual) : size != 17 + static_cast<int64>(ir.peaks.size())) return;
    const LocalLevels levels{stream.readDouble(), dual ? stream.readDouble() : 0., dual};
    if (!validMatch(matchKey, levels.fullDb) || !validMatch(liteMatchKey, levels.liteDb)) return;
    if (!neural) {
        ir.channels = stream.readByte();
        ir.seconds = stream.readDouble();
        if ((ir.channels != 1 && ir.channels != 2 && ir.channels != 4)
            || !std::isfinite(ir.seconds) || ir.seconds <= 0.) return;
        const auto count = static_cast<int>(ir.peaks.size());
        if (stream.read(ir.peaks.data(), count) != count) return;
        item.impulse = std::make_shared<const ImpulsePreview>(ir);
    }
    if (stream.getPosition() == size) item.levels = levels;
}
}

Result Store::import(const File& source, const std::atomic<bool>* cancelled, String* importedId)
{
    if (importedId) importedId->clear();
    const auto stopped = Result::fail("status.importCancelled");
    if (stopRequested(cancelled)) return stopped;
    try {
        const bool nam=source.hasFileExtension("nam");
        if (!nam && !source.hasFileExtension("wav")) return Result::fail("Select a .nam capture or .wav impulse");
        const auto data = readBytes(source, cancelled);
        if (stopRequested(cancelled)) return stopped;
        String format;
        ImpulsePreview ir;
        LocalLevels levels;
        if (nam) {
            const char* label = nullptr;
            levels = measureNam(spanOf(data), label, cancelled);
            format = label;
        } else {
            auto impulse = decodeWave(data);
            ir = previewOf(impulse);
            if (stopRequested(cancelled)) return stopped;
            IrRender render(std::move(impulse), probe::rate, probe::block, 2, ChannelProcessing::full);
            levels.fullDb = probe::measure(render, false, cancelled);
        }
        if (stopRequested(cancelled)) return stopped;
        store::LibraryLock lock(root, cancelled);
        if (stopRequested(cancelled)) return stopped;
        if (!lock.locked) return Result::fail("Local library is busy. Retry the import.");
        store::PathPins pins;
        if (!pins.storeRoot(root,true)) return Result::fail("Cannot open local audio library");
        const auto id = (nam ? namPrefix : irPrefix) + hash(data);
        const auto destination=root.getChildFile(id);
        const auto name=source.getFileNameWithoutExtension().substring(0,120);
        const MemoryBlock displayName(name.toRawUTF8(),name.getNumBytesAsUTF8());
        // Optional label for the library. Never read or parse the weights during a catalog scan.
        const auto saveFormat = [&](const File& dir) {
            if (format.isEmpty()) return;
            const auto label = dir.getChildFile("format.txt");
            if (!label.exists())
                writeSnapshot(label, MemoryBlock(format.toRawUTF8(), format.getNumBytesAsUTF8()), cancelled);
        };
        if (destination.isDirectory()) {
            if (!pins.directory(destination)) return Result::fail("Cannot access local audio entry");
            const auto target=payload(destination,nam);
            if (!resolve(id, cancelled)) {
                if (stopRequested(cancelled)) return stopped;
                const auto temp=destination.getChildFile(".repair-"+Uuid().toString());
                const bool repaired = writeSnapshot(temp, data, cancelled) && !stopRequested(cancelled) && store::publish(temp, target, true);
                temp.deleteFile();
                if (!repaired && !resolve(id, cancelled))
                    return stopRequested(cancelled) ? stopped : Result::fail("Cannot restore damaged local audio");
            }
            saveFormat(destination);
            if (!saveLevels(destination, levels, ir, cancelled))
                return stopRequested(cancelled) ? stopped : Result::fail("Cannot save the measured level");
            if (importedId) *importedId = id;
            return Result::ok();
        }
        const auto stage=root.getChildFile(".import-"+Uuid().toString());
        if (stage.createDirectory().failed()) return Result::fail("Cannot stage local audio file");
        auto staged=payload(stage,nam);
        saveFormat(stage);
        auto label=stage.getChildFile("name.txt");
        auto result=Result::fail("Cannot save local audio file");
        if (writeSnapshot(staged, data, cancelled) && writeSnapshot(label, displayName, cancelled)
            && saveLevels(stage, levels, ir, cancelled) && !stopRequested(cancelled)
            && (store::publish(stage, destination, false) || resolve(id, cancelled))) result = Result::ok();
        // Clean only the files staged by this import.
        if (stage.exists()) {
            staged.deleteFile();
            label.deleteFile();
            stage.getChildFile("format.txt").deleteFile();
            stage.getChildFile(levelFile).deleteFile();
            stage.deleteFile();
        }
        if (result.wasOk() && importedId) *importedId = id;
        return result.failed() && stopRequested(cancelled) ? stopped : result;
    } catch (const std::exception& e) { return stopRequested(cancelled) ? stopped : Result::fail(String::fromUTF8(e.what())); }
}

Store::ImportReport Store::importSelection(const Array<File>& selected, const std::atomic<bool>* cancelled)
{
    ImportReport report;
    Array<File> files;
    for (const auto& entry : selected) {
        if (stopRequested(cancelled)) return report;
        if (entry.isDirectory()) {
            bool found = false;
            for (const auto& child : RangedDirectoryIterator(entry, false, "*.nam;*.wav", File::findFiles, File::FollowSymlinks::no)) {
                if (stopRequested(cancelled)) return report;
                files.addIfNotAlreadyThere(child.getFile());
                found = true;
            }
            if (!found) report.errors.add(entry.getFileName() + " — No NAM or WAV files in this folder.");
        } else {
            files.addIfNotAlreadyThere(entry);
        }
    }
    report.total = files.size();
    for (const auto& file : files) {
        if (stopRequested(cancelled)) break;
        String id;
        if (const auto result = import(file, cancelled, &id); result.failed() && !stopRequested(cancelled))
            report.errors.add(file.getFileName() + " — " + result.getErrorMessage());
        else if (result.wasOk())
            report.importedIds.add(id);
    }
    return report;
}

std::vector<InstalledEffect> Store::list(const std::atomic<bool>* cancelled) const
{
    std::vector<InstalledEffect> items;
    store::PathPins rootPin;
    if (!rootPin.storeRoot(root,false)) return items;
    for(const auto& dir: root.findChildFiles(File::findDirectories,false,"local-*",File::FollowSymlinks::no)) {
        if (stopRequested(cancelled)) return {};
        const auto id=dir.getFileName();
        store::PathPins pins;
        const auto idText = id.toRawUTF8();
        if (!isId(idText) || !pins.directory(dir)) continue;
        const bool nam = hasNamPrefix(idText);
        const auto file = payload(dir, nam);
        const auto title = dir.getChildFile("name.txt");
        if (!file.existsAsFile() || !pins.binary(title) || title.getSize() > 1024) continue;
        const auto name = (nam ? "NAM " : "IR ") + String::charToString(0xb7) + " " + title.loadFileAsString().substring(0, 120);
        const auto type = nam ? InstalledEffect::Type::neural : InstalledEffect::Type::impulse;
        items.push_back({.id = id, .name = name, .type = type});
        readLevels(dir, pins, items.back());
        if (nam) {
            const auto label = dir.getChildFile("format.txt");
            if (label.existsAsFile() && pins.binary(label) && label.getSize() <= 16) {
                const auto format = label.loadFileAsString();
                if (format == "A2" || format == "Full/Lite" || format == "WaveNet" || format == "LSTM")
                    items.back().namFormat = format;
            }
        }
    }
    return items;
}

std::shared_ptr<const MemoryBlock> Store::resolveBytes(const String& id, const std::atomic<bool>* cancelled) const
{
    if (stopRequested(cancelled)) return {};
    const auto idText = id.toRawUTF8();
    if (!isId(idText)) return {};
    store::PathPins pins;
    const auto dir = root.getChildFile(id);
    const bool nam = hasNamPrefix(idText);
    const auto file=payload(dir,nam);
    if (!pins.storeRoot(root,false) || !pins.directory(dir) || !pins.binary(file)) return {};
    try {
        auto data = readBytes(file, cancelled);
        if (stopRequested(cancelled)) return {};
        if (id.fromLastOccurrenceOf("-",false,false)!=hash(data)) return {};
        return std::make_shared<const MemoryBlock>(std::move(data));
    } catch (const std::exception&) { return {}; }
}

LocalRenderFactory Store::resolve(const String& id, const std::atomic<bool>* cancelled) const
{
    return factory(resolveBytes(id, cancelled), hasNamPrefix(id.toRawUTF8()));
}

Result validate(const MemoryBlock& data, bool neural, String* namFormat)
{
    try {
        checkSize(static_cast<int64>(data.getSize()), neural);
        if (neural) {
            const auto format = validateNam(spanOf(data));
            if (namFormat) *namFormat = format;
        } else (void)decodeWave(data);
        return Result::ok();
    } catch (const std::exception& e) { return Result::fail(String::fromUTF8(e.what())); }
}

LocalRenderFactory factory(MemoryBlock data, bool neural)
{
    return factory(std::make_shared<const MemoryBlock>(std::move(data)), neural);
}

LocalRenderFactory factory(std::shared_ptr<const MemoryBlock> data, bool neural, ChannelProcessing placement)
{
    if (!data) return {};
    return [bytes = std::move(data), neural, placement]
        (double rate, int block, int channels, const ChoiceValues& values) -> std::unique_ptr<LocalRender>
    {
        if (!std::isfinite(rate) || rate < 8000 || rate > 384000 || block < 1 || (channels != 1 && channels != 2))
            throw std::runtime_error("Unsupported audio processing format");
        block = std::min(block, 16384);
        if (neural) {
            bool lite = false;
            for (const auto& [key, index] : values) {
                if (!validMode(key, index)) throw std::runtime_error("Invalid NAM mode");
                lite = index == liteMode;
            }
            return prepareNam(spanOf(*bytes), rate, block, channels, lite);
        }
        return std::make_unique<IrRender>(decodeWave(*bytes), rate, block, channels, placement);
    };
}
}
