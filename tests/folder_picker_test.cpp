// Folder picker path logic: listing order, going up, typed paths.
#include "folder_picker.h"
#include <cstdio>

using namespace oh;
namespace fp = oh::folder_picker;

static int failures = 0;
#define CHECK(c, ...) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); \
    std::fprintf(stderr, __VA_ARGS__); std::fprintf(stderr, "\n"); failures++; } } while (0)

int main() {
    auto v = fp::sorted({{"zeta.txt", false}, {"src", true}, {".git", true}, {"Docs", true},
                         {"..", true}, {"a.md", false}, {"build", true}});
    std::string order;
    for (auto& e : v) order += e.name + " ";
    CHECK(order == "build Docs src .git a.md zeta.txt ", "order: %s", order.c_str());

    CHECK(fp::up("/home/u/proj") == "/home/u", "up: %s", fp::up("/home/u/proj").c_str());
    CHECK(fp::up("/home/u/proj/") == "/home/u", "up with trailing slash: %s", fp::up("/home/u/proj/").c_str());
    CHECK(fp::up("/") == "/", "up at root stays: %s", fp::up("/").c_str());

    fs::path cur = "/home/u/proj", home = "/home/u";
    CHECK(fp::resolve("src", cur, home) == "/home/u/proj/src", "relative");
    CHECK(fp::resolve("../other/", cur, home) == "/home/u/other", "dotdot + trailing slash: %s",
          fp::resolve("../other/", cur, home).c_str());
    CHECK(fp::resolve("~", cur, home) == "/home/u", "tilde");
    CHECK(fp::resolve("~/code", cur, home) == "/home/u/code", "tilde path");
    CHECK(fp::resolve("/etc", cur, home) == "/etc", "absolute");
    CHECK(fp::resolve("~", cur, fs::path()) == "/home/u/proj/~", "no home: literal ~ (remote)");
    CHECK(fp::short_path("~/proj", 40) == "~/proj", "short path unchanged");
    std::string sp = fp::short_path("/tmp/a-very-long-folder-name/another-long-one/proj/src", 24);
    CHECK(sp == "\xE2\x80\xA6/proj/src", "short path keeps the tail at a separator: %s", sp.c_str());
    if (!failures) std::printf("folder_picker_test: ok\n");
    return failures ? 1 : 0;
}
