#include "artifact_loader.h"

#include <algorithm>
#include <cctype>
#include <fstream>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fs = std::filesystem;

std::string trim_artifact_line(std::string value) {
    const auto not_space = [](unsigned char ch) { return !std::isspace(ch); };
    value.erase(value.begin(), std::find_if(value.begin(), value.end(), not_space));
    value.erase(std::find_if(value.rbegin(), value.rend(), not_space).base(), value.end());
    while (!value.empty() && (value.back() == '\r' || value.back() == '\n')) {
        value.pop_back();
    }
    return value;
}

std::optional<fs::path> executable_directory() {
#if defined(_WIN32)
    wchar_t buffer[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) {
        return std::nullopt;
    }
    return fs::path(buffer).parent_path();
#else
    std::error_code ec;
    const fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    if (ec) {
        return std::nullopt;
    }
    return exe.parent_path();
#endif
}

std::vector<fs::path> artifact_search_paths(const char* filename) {
    std::vector<fs::path> paths;

    if (const auto exe_dir = executable_directory()) {
        paths.push_back(*exe_dir / filename);
    }

    const fs::path cwd = fs::current_path();
    paths.push_back(cwd / "artifacts" / filename);
    paths.push_back(cwd / filename);

    return paths;
}

std::optional<std::string> load_artifact_line(const char* filename) {
    for (const auto& path : artifact_search_paths(filename)) {
        std::ifstream input(path);
        if (!input) {
            continue;
        }

        std::string line;
        std::getline(input, line);
        line = trim_artifact_line(line);
        if (!line.empty()) {
            return line;
        }
    }

    return std::nullopt;
}
