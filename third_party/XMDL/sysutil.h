#ifndef SYSUTIL_H
#define SYSUTIL_H
#include <string>
#include <filesystem>
#include <windows.h>

namespace SysUtil {
    inline std::string GetExeDir() {
        char path[MAX_PATH];
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        return std::filesystem::path(path).parent_path().string();
    }

    inline std::string GetExePath() {
        char path[MAX_PATH];
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        return std::string(path);
    }

    inline std::string GetAssetPath(const std::string& relativePath) {
        return GetExeDir() + "\\" + relativePath;
    }

    inline bool FileExists(const std::string& path) {
        return std::filesystem::exists(path);
    }

    inline std::string GetFileName(const std::string& path) {
        return std::filesystem::path(path).filename().string();
    }

    inline std::string GetFileStem(const std::string& path) {
        return std::filesystem::path(path).stem().string();
    }

    inline std::string GetFileExtension(const std::string& path) {
        return std::filesystem::path(path).extension().string();
    }

    inline std::string StripExtension(const std::string& path) {
        return std::filesystem::path(path).replace_extension("").string();
    }

    inline std::string ReplaceExtension(const std::string& path, const std::string& ext) {
        return std::filesystem::path(path).replace_extension(ext).string();
    }
}
#endif