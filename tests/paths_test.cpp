// Portable mode: the marker next to the executable moves the config dir to <exe>/data.
#include "paths.h"
#include <cstdio>
#include <fstream>

using namespace oh;

int main(int argc, char** argv) {
    fs::path dir = argc > 1 ? fs::path(argv[1]) : fs::temp_directory_path() / "overheat_paths_test";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    int failures = 0;
    auto check = [&](bool ok, const char* what) {
        if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); failures++; }
    };
    const fs::path user = "/home/u/.config/overheat";
    check(!portable_mode(dir), "no marker: not portable");
    check(config_root(dir, user) == user, "no marker: user config dir");
    check(!portable_mode(fs::path()), "empty exe dir: not portable");
    fs::create_directories(dir / "portable.txt.d", ec);
    check(!portable_mode(dir), "a folder is not the marker");
    std::ofstream(dir / "portable.txt") << "";
    check(portable_mode(dir), "marker: portable");
    check(config_root(dir, user) == dir / "data", "marker: <exe>/data");
    fs::remove_all(dir, ec);
    if (!failures) std::printf("paths_test: ok\n");
    return failures ? 1 : 0;
}
