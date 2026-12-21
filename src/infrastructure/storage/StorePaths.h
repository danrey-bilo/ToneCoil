#pragma once

#include "CancellableInput.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <filesystem>
#include <vector>
#if JUCE_WINDOWS
 #ifndef NOMINMAX
  #define NOMINMAX
 #endif
 #include <windows.h>
 #include <io.h>
#else
 #include <unistd.h>
#endif

namespace tonecoil::store
{
// Storage operations are restricted to ordinary directories. On Windows,
// pinning prevents directory renames while those paths are in use.
class PathPins
{
public:
    PathPins() = default;
    PathPins (const PathPins&) = delete;
    PathPins& operator= (const PathPins&) = delete;

    ~PathPins()
    {
       #if JUCE_WINDOWS
        for (auto handle : handles) CloseHandle (handle);
       #endif
    }

    bool directory (const juce::File& path, bool create = false, bool managed = true)
    {
        if (path.isSymbolicLink()) return false;
        if (! path.isDirectory() && (! create || path.createDirectory().failed())) return false;
       #if JUCE_WINDOWS
        return pin (path, true, managed);
       #else
        juce::ignoreUnused (managed);
        return path.isDirectory() && ! path.isSymbolicLink();
       #endif
    }

    bool storeRoot (const juce::File& root, bool create)
    {
        std::vector<juce::File> parents;
        for (auto p = root; p != p.getParentDirectory();)
        {
            p = p.getParentDirectory();
            parents.push_back (p);
        }
        for (auto i = parents.rbegin(); i != parents.rend(); ++i)
        {
           #if JUCE_WINDOWS
            // Windows does not permit opening a volume root as a directory on
            // all filesystems. It cannot itself be swapped by an ordinary user.
            if (*i == i->getParentDirectory()) continue;
            if (! directory (*i, create, false)) return false;
           #else
            // POSIX systems may intentionally alias /tmp or /var.
            if (! i->isDirectory() && (! create || i->createDirectory().failed())) return false;
           #endif
        }
        return directory (root, create);
    }

    bool binary (const juce::File& file)
    {
       #if JUCE_WINDOWS
        return pin (file, false, true);
       #else
        return file.existsAsFile() && ! file.isSymbolicLink();
       #endif
    }

private:
   #if JUCE_WINDOWS
    bool pin (const juce::File& file, bool isDirectory, bool managed)
    {
        const DWORD flags = FILE_FLAG_OPEN_REPARSE_POINT | (isDirectory ? FILE_FLAG_BACKUP_SEMANTICS : 0);
        const DWORD access = isDirectory ? FILE_READ_ATTRIBUTES : GENERIC_READ;
        const DWORD share = FILE_SHARE_READ | (managed ? 0 : FILE_SHARE_WRITE);
        const auto h = CreateFileW (file.getFullPathName().toWideCharPointer(), access, share, nullptr, OPEN_EXISTING, flags, nullptr);
        if (h == INVALID_HANDLE_VALUE) return false;
        BY_HANDLE_FILE_INFORMATION info {};
        if (! GetFileInformationByHandle (h, &info) || (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0
            || ((info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) != isDirectory)
        {
            CloseHandle (h);
            return false;
        }
        handles.push_back (h);
        return true;
    }

    std::vector<HANDLE> handles;
   #endif
};

inline bool publish (const juce::File& from, const juce::File& to, bool replace)
{
   #if JUCE_WINDOWS
    const DWORD flags = MOVEFILE_WRITE_THROUGH | (replace ? MOVEFILE_REPLACE_EXISTING : 0);
    return MoveFileExW (from.getFullPathName().toWideCharPointer(), to.getFullPathName().toWideCharPointer(), flags) != FALSE;
   #else
    if (! replace && to.exists()) return false;
    std::error_code error;
    std::filesystem::rename (std::filesystem::u8path (from.getFullPathName().toRawUTF8()),
                             std::filesystem::u8path (to.getFullPathName().toRawUTF8()), error);
    return ! error;
   #endif
}

// Exclusive creation: a pre-existing file, hard link or dangling symlink must
// never be opened for writing, even if it happens to use our temporary name.
inline bool writeNew (const juce::File& destination, juce::InputStream& input, juce::int64 size,
                      const std::atomic<bool>* cancelled = nullptr)
{
    if (stopRequested(cancelled)) return false;
   #if JUCE_WINDOWS
    FILE* file = nullptr;
    if (_wfopen_s (&file, destination.getFullPathName().toWideCharPointer(), L"wbx") != 0) return false;
   #else
    auto* file = std::fopen (destination.getFullPathName().toRawUTF8(), "wbx");
   #endif
    if (file == nullptr) return false;
    std::array<char, 65536> buffer;
    while (size > 0 && !stopRequested(cancelled))
    {
        const auto count = input.read (buffer.data(), static_cast<int> (std::min<juce::int64> (size, buffer.size())));
        if (count <= 0 || std::fwrite (buffer.data(), 1, static_cast<size_t> (count), file) != static_cast<size_t> (count))
            break;
        size -= count;
    }
    bool complete = size == 0 && !stopRequested(cancelled) && input.read (buffer.data(), 1) == 0 && std::fflush (file) == 0;
   #if JUCE_WINDOWS
    complete = complete && _commit (_fileno (file)) == 0;
   #else
    complete = complete && fsync (fileno (file)) == 0;
   #endif
    return std::fclose (file) == 0 && complete && !stopRequested(cancelled);
}
}
