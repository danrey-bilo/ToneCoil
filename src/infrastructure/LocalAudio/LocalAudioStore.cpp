#include "LocalAudioStore.h"
#include "core/audio/LocalAudioId.h"
#include "NamRuntime.h"
#include "FileRateRender.h"
#include "infrastructure/storage/StorePaths.h"
#include "infrastructure/storage/LibraryLock.h"
#include <juce_cryptography/juce_cryptography.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_dsp/juce_dsp.h>
#include <cmath>

namespace tonecoil::localAudio {
namespace {
using namespace juce;
using store::stopRequested;
constexpr int maxBytes = 16 * 1024 * 1024;
String hash(const MemoryBlock& data) { return SHA256(data).toHexString(); }
std::span<const unsigned char> spanOf(const MemoryBlock& data)
{
    return {static_cast<const unsigned char*>(data.getData()),data.getSize()};
}
MemoryBlock readBytes(const File& file, const std::atomic<bool>* cancelled)
{
    FileInputStream stream(file);
    if (!stream.openedOk() || stream.getTotalLength()<=0 || stream.getTotalLength()>maxBytes)
        throw std::runtime_error("Local audio file must be between 1 byte and 16 MiB");
    MemoryBlock data;
    store::CancellableInput input(stream, cancelled);
    input.readIntoMemoryBlock(data, maxBytes + 1);
    if (stopRequested(cancelled)) return {};
    if (data.getSize()!=static_cast<size_t>(stream.getTotalLength()) || data.getSize()>maxBytes)
        throw std::runtime_error("Local audio file changed while reading");
    return data;
}
struct Impulse {
    AudioBuffer<float> samples;
    double rate;
};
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
        || reader->sampleRate>192000 || reader->lengthInSamples<1 || reader->lengthInSamples>10*reader->sampleRate)
        throw std::runtime_error("Select a 1, 2 or 4 channel WAV impulse of up to 10 seconds, 8-192 kHz");
    Impulse ir{AudioBuffer<float>(static_cast<int>(reader->numChannels),static_cast<int>(reader->lengthInSamples)),reader->sampleRate};
    if (!reader->read(&ir.samples,0,ir.samples.getNumSamples(),0,true,true))
        throw std::runtime_error("WAV samples could not be read");
    for (int i=0;i<ir.samples.getNumChannels();++i) {
        const auto* p=ir.samples.getReadPointer(i);
        if (!std::all_of(p,p+ir.samples.getNumSamples(),[](float x){return std::isfinite(x);}))
            throw std::runtime_error("Impulse contains non-finite samples");
    }
    return ir;
}
class IrRender final : public LocalRender {
public:
    IrRender(Impulse ir,int block,int channels) : rate(ir.rate)
    {
        const auto length = ir.samples.getNumSamples();
        // Approximate both kernel and input histories in the frequency domain.
        const int paths = channels == 1 ? 1 : ir.samples.getNumChannels() == 4 ? 4 : 2;
        bytes = std::uint64_t(paths) * (8ull * length + block) * sizeof(float);
        seconds = length / ir.rate;
        const dsp::ProcessSpec spec{rate, static_cast<uint32>(block), static_cast<uint32>(channels)};
        if (ir.samples.getNumChannels() == 4) {
            // True stereo WAV order: left input to L/R, then right input to L/R.
            if (channels == 1) {
                AudioBuffer<float> mono(1, length);
                mono.clear();
                for (int c = 0; c < 4; ++c) mono.addFrom(0, 0, ir.samples, c, 0, length, 0.5f);
                ir.samples = std::move(mono);
            } else {
                AudioBuffer<float> direct(2, length), cross(2, length);
                direct.copyFrom(0, 0, ir.samples, 0, 0, length);
                direct.copyFrom(1, 0, ir.samples, 3, 0, length);
                cross.copyFrom(0, 0, ir.samples, 2, 0, length);
                cross.copyFrom(1, 0, ir.samples, 1, 0, length);
                crossConvolution = std::make_unique<dsp::Convolution>(dsp::Convolution::NonUniform{512});
                crossConvolution->loadImpulseResponse(std::move(cross), ir.rate, dsp::Convolution::Stereo::yes,
                    dsp::Convolution::Trim::no, dsp::Convolution::Normalise::no);
                crossConvolution->prepare(spec);
                crossInput.setSize(2, block);
                ir.samples = std::move(direct);
            }
        }
        const bool stereo=ir.samples.getNumChannels()==2 && channels==2;
        convolution.loadImpulseResponse(std::move(ir.samples),ir.rate,
            stereo ? dsp::Convolution::Stereo::yes : dsp::Convolution::Stereo::no,
            dsp::Convolution::Trim::no,dsp::Convolution::Normalise::no);
        convolution.prepare(spec);
    }
    void process(float* const* channels,int count,int frames) override
    {
        dsp::AudioBlock<float> audio(channels,static_cast<size_t>(count),static_cast<size_t>(frames));
        if (!crossConvolution) {
            convolution.process(dsp::ProcessContextReplacing<float>(audio));
            return;
        }
        for (int start = 0; start < frames; start += crossInput.getNumSamples()) {
            const int n = std::min(frames - start, crossInput.getNumSamples());
            crossInput.copyFrom(0, 0, channels[1] + start, n);
            crossInput.copyFrom(1, 0, channels[0] + start, n);
            auto cross = dsp::AudioBlock<float>(crossInput).getSubBlock(0, static_cast<size_t>(n));
            auto direct = audio.getSubBlock(static_cast<size_t>(start), static_cast<size_t>(n));
            crossConvolution->process(dsp::ProcessContextReplacing<float>(cross));
            convolution.process(dsp::ProcessContextReplacing<float>(direct));
            direct.add(cross);
        }
    }
    double tail() const noexcept override { return seconds; }
    void describe(SlotOptions& options) const override { options.sourceSampleRate = rate; }
    std::uint64_t estimatedBytes() const noexcept override { return bytes; }
private:
    std::uint64_t bytes = 0;
    double rate;
    dsp::Convolution convolution{dsp::Convolution::NonUniform{512}};
    std::unique_ptr<dsp::Convolution> crossConvolution;
    AudioBuffer<float> crossInput;
    double seconds = 0.;
};
File payload(const File& dir,bool nam) { return dir.getChildFile(nam ? "model.nam" : "impulse.wav"); }
bool writeSnapshot(const File& file, const MemoryBlock& bytes, const std::atomic<bool>* cancelled)
{
    MemoryInputStream stream(bytes,false);
    return store::writeNew(file, stream, static_cast<int64>(bytes.getSize()), cancelled);
}
}

Result Store::import(const File& source, const std::atomic<bool>* cancelled)
{
    const auto stopped = Result::fail("status.importCancelled");
    if (stopRequested(cancelled)) return stopped;
    try {
        const bool nam=source.hasFileExtension("nam");
        if (!nam && !source.hasFileExtension("wav")) return Result::fail("Select a .nam capture or .wav impulse");
        auto data = readBytes(source, cancelled);
        if (stopRequested(cancelled)) return stopped;
        if (auto result = validate(data, nam); result.failed()) return stopRequested(cancelled) ? stopped : result;
        store::LibraryLock lock(root, cancelled);
        if (stopRequested(cancelled)) return stopped;
        if (!lock.locked) return Result::fail("Local library is busy. Retry the import.");
        store::PathPins pins;
        if (!pins.storeRoot(root,true)) return Result::fail("Cannot open local audio library");
        const auto id = (nam ? namPrefix : irPrefix) + hash(data);
        const auto destination=root.getChildFile(id);
        const auto name=source.getFileNameWithoutExtension().substring(0,120);
        const MemoryBlock displayName(name.toRawUTF8(),name.getNumBytesAsUTF8());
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
            return Result::ok();
        }
        const auto stage=root.getChildFile(".import-"+Uuid().toString());
        if (stage.createDirectory().failed()) return Result::fail("Cannot stage local audio file");
        auto staged=payload(stage,nam);
        auto label=stage.getChildFile("name.txt");
        auto result=Result::fail("Cannot save local audio file");
        if (writeSnapshot(staged, data, cancelled) && writeSnapshot(label, displayName, cancelled) && !stopRequested(cancelled)
            && (store::publish(stage, destination, false) || resolve(id, cancelled))) result = Result::ok();
        // Clean only the files staged by this import.
        if (stage.exists()) { staged.deleteFile(); label.deleteFile(); stage.deleteFile(); }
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
        if (const auto result = import(file, cancelled); result.failed() && !stopRequested(cancelled))
            report.errors.add(file.getFileName() + " — " + result.getErrorMessage());
        else if (result.wasOk())
            ++report.imported;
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
    }
    return items;
}

LocalRenderFactory Store::resolve(const String& id, const std::atomic<bool>* cancelled) const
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
        return factory(std::move(data), nam);
    } catch (const std::exception&) { return {}; }
}

Result validate(const MemoryBlock& data, bool neural)
{
    if (data.getSize() == 0 || data.getSize() > maxBytes) return Result::fail("Audio data exceeds 16 MiB");
    try {
        if (neural) validateNam(spanOf(data)); else (void)decodeWave(data);
        return Result::ok();
    } catch (const std::exception& e) { return Result::fail(String::fromUTF8(e.what())); }
}

LocalRenderFactory factory(MemoryBlock data, bool neural)
{
    return factory(std::make_shared<const MemoryBlock>(std::move(data)), neural);
}

LocalRenderFactory factory(std::shared_ptr<const MemoryBlock> data, bool neural)
{
    if (!data) return {};
    return [bytes = std::move(data), neural]
        (double rate, int block, int channels) -> std::unique_ptr<LocalRender>
    {
        if (!std::isfinite(rate) || rate < 8000 || rate > 384000 || block < 1 || (channels != 1 && channels != 2))
            throw std::runtime_error("Unsupported audio processing format");
        block = std::min(block, 16384);
        if (neural) return prepareNam(spanOf(*bytes), rate, block, channels);
        auto ir = decodeWave(*bytes);
        return atFileRate(rate, ir.rate, block, channels, [&](int nativeBlock) {
            return std::make_unique<IrRender>(std::move(ir), nativeBlock, channels);
        });
    };
}
}
