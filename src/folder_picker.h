#pragma once
// Folder picker (File: Open Folder..., Add Folder to Workspace): the pure path logic
// behind the browsable list in workspace.cpp, kept apart so it can be unit tested.
#include "types.h"
#include <string>
#include <utility>
#include <vector>

namespace oh::folder_picker {

struct Entry {
    std::string name;
    bool is_dir = false;
};

// Listing order: folders, then dot-folders, then files; case-insensitive by name
// within each group. "." and ".." from the listing are dropped.
std::vector<Entry> sorted(std::vector<Entry> entries);

// One level up; a root ("/", "C:\\") stays itself.
fs::path up(const fs::path& dir);

// A typed path: "~" and "~/x" under `home` (when `home` is set), absolute as is,
// anything else relative to `current`; lexically normalised, no trailing separator.
fs::path resolve(const std::string& typed, const fs::path& current, const fs::path& home);

// `path` cut from the left to at most `max` characters at a separator ("…/proj/src"),
// so the folder being browsed stays visible in a narrow palette.
std::string short_path(const std::string& path, size_t max);

} // namespace oh::folder_picker
