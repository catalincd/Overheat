#pragma once
#include "types.h"
#include "editor/motion.h"
#include <cstdint>
#include <vector>

namespace oh {

class TextBuffer;

class CursorSet {
public:
    void set_primary(Position pos);
    void add_cursor(Position pos);
    void clear_secondary();

    void move_left(const TextBuffer& buf, bool select = false);
    void move_right(const TextBuffer& buf, bool select = false);
    void move_up(const TextBuffer& buf, bool select = false);
    void move_down(const TextBuffer& buf, bool select = false);
    void move_home(const TextBuffer& buf, bool select = false);
    void move_end(const TextBuffer& buf, bool select = false);
    void move_word_left(const TextBuffer& buf, bool select = false);
    void move_word_right(const TextBuffer& buf, bool select = false);
    void move_page_up(const TextBuffer& buf, size_t page_lines, bool select = false);
    void move_page_down(const TextBuffer& buf, size_t page_lines, bool select = false);
    void move_to_start(const TextBuffer& buf, bool select = false);
    void move_to_end(const TextBuffer& buf, bool select = false);
    // 4coder-style motions: by `motion::Boundary` runs (dir -1 / +1), and to the
    // previous / next blank line (Ctrl+Up/Down).
    void move_boundary(const TextBuffer& buf, int dir, motion::Boundary b, bool select = false);
    // Byte offset of the boundary `dir` hops to from `offset` (start of the previous run for
    // -1, end of the next run for +1); the 4coder-style deletes erase the run between the
    // cursor and this offset.
    size_t boundary_offset(const TextBuffer& buf, size_t offset, motion::Boundary b, int dir) const;
    // ... and of the 4coder "snipe" run (motion::snipe) next to `offset`.
    size_t snipe_offset(const TextBuffer& buf, size_t offset, int dir) const;
    void move_blank_line(const TextBuffer& buf, int dir, bool select = false);

    void select_all(const TextBuffer& buf);
    void select_word(const TextBuffer& buf);
    void select_line(const TextBuffer& buf);
    // Moves the primary head, keeping its anchor (mouse drag selection).
    void extend_primary(Position pos);
    void add_selection(Selection s);
    // Replaces every selection (index 0 stays primary until merging reorders them).
    void set_selections(std::vector<Selection> sels);

    const std::vector<Selection>& selections() const { return selections_; }
    const Selection& primary() const { return selections_[0]; }
    Position primary_pos() const { return selections_[0].head; }

    size_t preferred_col() const { return preferred_col_; }
    void set_preferred_col(size_t c) { preferred_col_ = c; }

private:
    std::vector<Selection> selections_ = {{{0,0},{0,0}}};
    size_t preferred_col_ = SIZE_MAX;  // display column; SIZE_MAX = derive from head

    void update_preferred_col();
    size_t vertical_target_col(const TextBuffer& buf, size_t line);
    void merge_overlapping();
};

} // namespace oh
