// Unit tests for the syntax-aware expand / shrink selection bracket step.
#include "editor/buffer.h"
#include "editor/editor.h"
#include "editor/syntax.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

namespace oh { void request_redraw() {} }
using namespace oh;

namespace {

Editor editor;

std::string selected_text(Editor& ed) {
    std::string out;
    for (const Selection& s : ed.cursors().selections()) {
        size_t a = ed.buffer().offset_of(s.min().line, s.min().col);
        size_t b = ed.buffer().offset_of(s.max().line, s.max().col);
        out += ed.buffer().text().substr(a, b - a);
    }
    return out;
}

void load(Editor& ed, const std::string& src) {
    ed.load_content(fs::path("syntax_selection_test"), src);
    ed.set_language("c");
    ed.syntax().update(ed.buffer());
    while (!ed.syntax().poll()) std::this_thread::sleep_for(std::chrono::milliseconds(1));
}

// Expands `expand` times from the caret, then shrinks `shrink` times; returns the text.
std::string run(Editor& ed, const std::string& src, size_t caret, int expand, int shrink) {
    load(ed, src);
    ed.cursors().set_primary({0, caret});
    for (int i = 0; i < expand; i++) ed.expand_selection();
    for (int i = 0; i < shrink; i++) ed.shrink_selection();
    return selected_text(ed);
}

int failures = 0;

void check(const char* what, const std::string& got, const std::string& want) {
    if (got != want) {
        std::printf("FAIL %s: got '%s' want '%s'\n", what, got.c_str(), want.c_str());
        failures++;
    }
}

} // namespace

int main() {
    // Caret on the operand of a parenthesized expression: token -> content -> whole node.
    check("paren token", run(editor, "int x = (a + b);", 9, 1, 0), "a");
    check("paren content", run(editor, "int x = (a + b);", 9, 2, 0), "a + b");
    check("paren whole", run(editor, "int x = (a + b);", 9, 3, 0), "(a + b)");
    check("paren shrink whole", run(editor, "int x = (a + b);", 9, 3, 1), "a + b");
    check("paren shrink content", run(editor, "int x = (a + b);", 9, 3, 2), "a");

    // String literal: content is the string body, next expand selects the quotes too.
    check("string content", run(editor, "\"hi\"", 1, 1, 0), "hi");
    check("string whole", run(editor, "\"hi\"", 1, 2, 0), "\"hi\"");
    check("string shrink", run(editor, "\"hi\"", 1, 2, 1), "hi");

    // Single pair inside a statement: content -> whole pair.
    check("nested token", run(editor, "int f() { return (x); }", 18, 1, 0), "x");
    check("nested whole", run(editor, "int f() { return (x); }", 18, 2, 0), "(x)");
    check("nested shrink", run(editor, "int f() { return (x); }", 18, 2, 1), "x");

    // No brackets: plain token expansion is untouched.
    check("plain token", run(editor, "int x = 5;", 8, 1, 0), "5");

    if (failures) {
        std::printf("%d failure(s)\n", failures);
        return 1;
    }
    std::printf("all syntax selection checks passed\n");
    return 0;
}
