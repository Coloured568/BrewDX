#pragma once

#include <filesystem>
#include <string>

namespace fs = std::filesystem;

inline std::vector<std::string> list_directories(const fs::path& path) {
    std::vector<std::string> dirs;
    for (auto& p : fs::directory_iterator(path)) {
        if (fs::is_directory(p)) {
            dirs.push_back(p.path().string());
        }
    }
    return dirs;
}


inline std::string filename_from_url(const std::string& url) {
    return std::filesystem::path(url).filename().string();
}

