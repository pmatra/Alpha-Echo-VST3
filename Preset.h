#pragma once
#include <filesystem>
#include <cstdio>

#ifdef _WIN32
#include <windows.h>
#endif

// Create exclusively, even if another writer chose this path after the dialog.
inline bool saveNewPreset(std::filesystem::path path, const void* data, size_t bytes) {
    path.replace_extension(".alphaecho");
#ifdef _WIN32
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD count = 0;
    bool ok = WriteFile(f, data, DWORD(bytes), &count, nullptr) && count == bytes;
    return CloseHandle(f) && ok;
#else
    auto* f = std::fopen(path.c_str(), "wbx");
    if (!f) return false;
    const bool written = std::fwrite(data, 1, bytes, f) == bytes;
    return std::fclose(f) == 0 && written;
#endif
}
