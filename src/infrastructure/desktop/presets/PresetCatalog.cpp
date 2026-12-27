#include "PresetCatalog.h"
#include "usecases/presets/PresetFormat.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/packages/PackageLibrary.h"
#include <algorithm>
#include <filesystem>
#include <set>

namespace tonecoil::presetCatalog
{
namespace
{
bool visitLocalPresets(const juce::File& root, const juce::File& factory, juce::Array<juce::File>& unreadable,
                       const auto& consider, const auto& stopped)
{
    using namespace juce;
    namespace fs = std::filesystem;
   #if JUCE_WINDOWS
    const fs::path rootPath(root.getFullPathName().toWideCharPointer());
   #else
    const fs::path rootPath(root.getFullPathName().toRawUTF8());
   #endif
    const auto asFile = [](const fs::path& path) {
        const auto utf8 = path.u8string();
        return File(String::fromUTF8(reinterpret_cast<const char*>(utf8.c_str())));
    };
    std::error_code error;
    const bool exists = fs::exists(rootPath, error);
    if (error && error != std::errc::no_such_file_or_directory)
        throw fs::filesystem_error("Cannot check preset root", rootPath, error);
    if (!exists) return true;

    std::vector<fs::path> pending{rootPath};
    while (!pending.empty()) {
        if (stopped()) return false;
        auto path = std::move(pending.back());
        pending.pop_back();
        fs::directory_iterator it(path, error), end;
        if (error) {
            if (path == rootPath) throw fs::filesystem_error("Cannot open preset root", path, error);
            unreadable.addIfNotAlreadyThere(asFile(path));
            continue;
        }
        for (; it != end && !error; it.increment(error)) {
            if (stopped()) return false;
            const auto file = asFile(it->path());
            if (file == factory) continue;
            std::error_code entryError;
            const bool directory = it->is_directory(entryError);
            if (entryError) {
                if (entryError != std::errc::no_such_file_or_directory) unreadable.addIfNotAlreadyThere(asFile(path));
            } else if (directory) {
                if (!file.isSymbolicLink()) pending.push_back(it->path());
            } else if (file.hasFileExtension(presetFormat::extensions)) {
                consider(file);
            }
        }
        if (error) unreadable.addIfNotAlreadyThere(asFile(path));
    }
    std::sort(unreadable.begin(), unreadable.end());
    return true;
}
}

juce::String Index::name(const juce::File& file) const
{
    return file.getFileNameWithoutExtension();
}

juce::String Index::bank(const juce::File& file, const juce::File& root) const
{
    if (file.isAChildOf(factoryRoot(root))) return file.getParentDirectory().getFileName();
    const auto folder = file.getParentDirectory();
    return file.isAChildOf(root) ? folder.getRelativePathFrom(root).replaceCharacter('\\', '/') : folder.getFileName();
}

juce::File factoryRoot(const juce::File& root)
{
    return root.getChildFile("Factory");
}

juce::File firstSessionPreset(const juce::File& root)
{
    return factoryRoot(root).getChildFile("Sunset Drive/Golden Hour.tonecoilpreset");
}

std::string_view factoryData(const juce::File& file, const juce::File& root)
{
    const auto bank = file.getParentDirectory();
    if (bank.getParentDirectory() != factoryRoot(root) || !file.hasFileExtension(".tonecoilpreset"))
        return {};
    const auto collection = bank.getFileName();
    const auto name = file.getFileNameWithoutExtension();
    for (const auto& preset : PackageLibrary::factoryPresets())
        if (preset.collection == collection && preset.name == name && preset.data)
            return {preset.data, preset.size};
    return {};
}

bool isFactory(const juce::File& file, const juce::File& root)
{
    // Preserve read-only behavior for older banks stored alongside the user's presets.
    return file.isAChildOf(root) && file.getParentDirectory() != root
        && !file.isAChildOf(root.getChildFile("User"));
}

juce::String userStamp(const juce::File& file, const juce::File& root)
{
    const auto user = root.getChildFile("User");
    if (!file.isAChildOf(user) || !file.hasFileExtension(presetFormat::extensions)
        || !file.existsAsFile() || file.isSymbolicLink() || root.isSymbolicLink()) return {};
    for (auto folder = file.getParentDirectory(); folder != root; folder = folder.getParentDirectory())
        if (folder.isSymbolicLink() || folder == folder.getParentDirectory()) return {};
    return juce::String(file.getFileIdentifier()) + ":" + juce::String(file.getSize())
        + ":" + juce::String(file.getLastModificationTime().toMilliseconds());
}

Index available(const juce::File& root, const juce::StringArray& modules, const juce::File& selected,
                const std::atomic<bool>* cancelled)
{
    using namespace juce;
    const auto stopped = [&] { return cancelled && cancelled->load(std::memory_order_relaxed); };
    if (stopped()) return {};
    Index result;
    std::set<File> examined;
    const auto includePreset = [&](const File& file, bool allowMissing) {
        StringArray dependencies;
        if (!PluginProcessor::presetAvailable(file, modules, allowMissing, cancelled, &dependencies, root)) return false;
        result.files.add(file);
        result.dependencies.emplace(file, std::move(dependencies));
        return true;
    };
    const auto factory = factoryRoot(root);
    for (const auto& preset : PackageLibrary::factoryPresets()) {
        if (stopped()) return {};
        if (!presetFormat::safeLabel(preset.collection) || !presetFormat::safeLabel(preset.name)) continue;
        const auto file = factory.getChildFile(preset.collection).getChildFile(preset.name + ".tonecoilpreset");
        if (examined.insert(file).second) includePreset(file, false);
    }
    const auto user = root.getChildFile("User");
    const auto consider = [&](const File& file) {
        if (stopped() || file == File{} || file.isAChildOf(factory) || !examined.insert(file).second
            || !file.existsAsFile() || file.getSize() > presetFormat::maxBytes) return;
        if (!includePreset(file, file.isAChildOf(user))) return;
        if (auto stamp = userStamp(file, root); stamp.isNotEmpty())
            result.userStamps.emplace(file, std::move(stamp));
    };
    if (!visitLocalPresets(root, factory, result.unreadableFolders, consider, stopped)) return {};
    consider(selected);
    std::sort(result.files.begin(), result.files.end(), [&](const File& a, const File& b) {
        const int order = result.name(a).compareNatural(result.name(b));
        return order ? order < 0 : a.getFullPathName() < b.getFullPathName();
    });
    return result;
}

Scanner::~Scanner()
{
    requestStop();
    if (worker.joinable()) worker.join();
}

std::future<Index> Scanner::scan(juce::File root, juce::StringArray modules, juce::File selected,
                                 std::shared_ptr<std::atomic<bool>> cancelled)
{
    if (!cancelled) cancelled = std::make_shared<std::atomic<bool>>(false);
    std::packaged_task<Index()> job([root = std::move(root), modules = std::move(modules),
                                      selected = std::move(selected), cancelled] {
        return available(root, modules, selected, cancelled.get());
    });
    auto result = job.get_future();
    {
        std::lock_guard lock(guard);
        if (stopping) {
            cancelled->store(true, std::memory_order_relaxed);
            job();
            return result;
        }
        if (!worker.joinable()) worker = std::thread([this] { run(); });
        jobs.push_back({std::move(cancelled), std::move(job)});
    }
    changed.notify_one();
    return result;
}

void Scanner::requestStop()
{
    std::deque<Scan> remaining;
    {
        std::lock_guard lock(guard);
        stopping = true;
        if (active) active->store(true, std::memory_order_relaxed);
        remaining.swap(jobs);
    }
    changed.notify_one();
    for (auto& scan : remaining) {
        scan.cancelled->store(true, std::memory_order_relaxed);
        scan.job();
    }
}

void Scanner::run()
{
    std::unique_lock lock(guard);
    for (;;) {
        changed.wait(lock, [&] { return stopping || !jobs.empty(); });
        if (stopping) return;
        auto scan = std::move(jobs.front());
        jobs.pop_front();
        active = scan.cancelled;
        lock.unlock();
        scan.job();
        // The future is ready before the owner is notified. No lock is held.
        if (onComplete) onComplete();
        lock.lock();
        active.reset();
    }
}
}
