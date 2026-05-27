#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

std::optional<std::filesystem::path> executable_directory();

// Trim whitespace and line endings from a single-line artifact value.
std::string trim_artifact_line(std::string value);

// Search paths for files living next to the exe / in artifacts/.
std::vector<std::filesystem::path> artifact_search_paths(const char* filename);

// Read the first non-empty line from the first matching path.
std::optional<std::string> load_artifact_line(const char* filename);
