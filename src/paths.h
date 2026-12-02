#pragma once
#include "types.h"

namespace oh {

// True portable mode (SciTE / Notepad++): a `portable.txt` marker next to the executable
// keeps settings, themes, sessions and workspaces in <exe dir>/data instead of the user
// config dir (~/.config/overheat, %APPDATA%\Overheat). The Windows portable zip ships it.
bool portable_mode(const fs::path& exe_dir);

// <exe_dir>/data in portable mode, else `user_dir`.
fs::path config_root(const fs::path& exe_dir, const fs::path& user_dir);

} // namespace oh
