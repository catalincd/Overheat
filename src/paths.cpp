#include "paths.h"

namespace oh {

bool portable_mode(const fs::path& exe_dir) {
    std::error_code ec;
    return !exe_dir.empty() && fs::is_regular_file(exe_dir / "portable.txt", ec);
}

fs::path config_root(const fs::path& exe_dir, const fs::path& user_dir) {
    return portable_mode(exe_dir) ? exe_dir / "data" : user_dir;
}

} // namespace oh
