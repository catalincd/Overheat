// Command palette recency: touch / rank / persistence / empty-query order.
#include "ui/recent_commands.h"
#include <cstdio>

using namespace oh;

static int failures = 0;
#define CHECK(c, what) do { if (!(c)) { std::fprintf(stderr, "FAIL: %s\n", what); failures++; } } while (0)

int main() {
    std::vector<std::string> list;
    recent::touch(list, "save");
    recent::touch(list, "find");
    recent::touch(list, "save");
    CHECK((list == std::vector<std::string>{"save", "find"}), "touch moves to front without duplicates");
    for (int i = 0; i < 12; i++) recent::touch(list, "c" + std::to_string(i));
    CHECK(list.size() == recent::CAP && list.front() == "c11", "capped at CAP, newest first");
    CHECK(recent::rank(list, "c11") == 0 && recent::rank(list, "save") == SIZE_MAX, "rank");
    CHECK(recent::split(recent::join(list)) == list, "join/split round trip");
    CHECK(recent::split("").empty() && recent::split(",a,,b").size() == 2, "split skips empties");

    std::vector<std::string> names{"open", "save", "find", "quit"};
    auto order = recent::order_empty(names, {"quit", "save"});
    CHECK((order == std::vector<size_t>{3, 1, 0, 2}), "empty query: newest recent first, rest in order");
    if (!failures) std::printf("recent_commands_test: ok\n");
    return failures ? 1 : 0;
}
