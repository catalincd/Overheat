#pragma once
// Command palette: recently run commands first (by command name, newest first). Pure
// helpers so the ordering is unit tested; the list persists as `palette_recent`.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace oh::recent {

constexpr size_t CAP = 8;

// Moves `name` to the front (no duplicates), keeping at most CAP names.
inline void touch(std::vector<std::string>& list, const std::string& name) {
    list.erase(std::remove(list.begin(), list.end(), name), list.end());
    list.insert(list.begin(), name);
    if (list.size() > CAP) list.resize(CAP);
}

// 0 for the most recent, SIZE_MAX when not recent.
inline size_t rank(const std::vector<std::string>& list, const std::string& name) {
    auto it = std::find(list.begin(), list.end(), name);
    return it == list.end() ? SIZE_MAX : static_cast<size_t>(it - list.begin());
}

// Settings form: comma-separated (command names have no commas).
inline std::string join(const std::vector<std::string>& list) {
    std::string out;
    for (auto& n : list) out += (out.empty() ? "" : ",") + n;
    return out;
}
inline std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> out;
    size_t a = 0;
    while (a <= s.size()) {
        size_t b = s.find(',', a);
        if (b == std::string::npos) b = s.size();
        if (b > a && out.size() < CAP) out.push_back(s.substr(a, b - a));
        a = b + 1;
    }
    return out;
}

// Order for an empty query: recent commands first, newest first; the rest keep their order.
// `names[i]` is item i's command name; returns item indices.
inline std::vector<size_t> order_empty(const std::vector<std::string>& names, const std::vector<std::string>& list) {
    std::vector<size_t> idx(names.size());
    for (size_t i = 0; i < idx.size(); i++) idx[i] = i;
    std::stable_sort(idx.begin(), idx.end(), [&](size_t a, size_t b) { return rank(list, names[a]) < rank(list, names[b]); });
    return idx;
}

} // namespace oh::recent
