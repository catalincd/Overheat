#include "folder_picker.h"
#include <algorithm>
#include <cctype>

namespace oh::folder_picker {

namespace {
std::string lower(const std::string& s) {
    std::string out(s);
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}
int group(const Entry& e) { return !e.is_dir ? 2 : (!e.name.empty() && e.name[0] == '.') ? 1 : 0; }
} // namespace

std::vector<Entry> sorted(std::vector<Entry> entries) {
    entries.erase(std::remove_if(entries.begin(), entries.end(),
                                 [](const Entry& e) { return e.name.empty() || e.name == "." || e.name == ".."; }),
                  entries.end());
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        int ga = group(a), gb = group(b);
        if (ga != gb) return ga < gb;
        std::string la = lower(a.name), lb = lower(b.name);
        return la != lb ? la < lb : a.name < b.name;
    });
    return entries;
}

fs::path up(const fs::path& dir) {
    fs::path p = dir.lexically_normal();
    if (p.has_filename() == false && p.has_parent_path() && p != p.root_path()) p = p.parent_path();  // "a/b/"
    fs::path parent = p.parent_path();
    return parent.empty() || p == p.root_path() ? p : parent;
}

fs::path resolve(const std::string& typed, const fs::path& current, const fs::path& home) {
    fs::path p;
    if (!home.empty() && (typed == "~" || typed.rfind("~/", 0) == 0 || typed.rfind("~\\", 0) == 0))
        p = typed.size() > 2 ? home / typed.substr(2) : home;
    else
        p = fs::path(typed);
    if (p.is_relative()) p = current / p;
    p = p.lexically_normal();
    if (!p.has_filename() && p != p.root_path()) p = p.parent_path();  // drop a trailing '/'
    return p;
}

std::string short_path(const std::string& path, size_t max) {
    if (path.size() <= max || max < 8) return path;
    size_t cut = path.size() - (max - 4);  // room for "…/" (the ellipsis is 3 bytes, 1 column)
    size_t sep = path.find('/', cut);
    if (sep == std::string::npos) sep = cut - 1;
    return "\xE2\x80\xA6" + path.substr(sep);
}

} // namespace oh::folder_picker
