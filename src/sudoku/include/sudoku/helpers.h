#ifndef EXT_HELPERS_H
#define EXT_HELPERS_H

#include "puzzle.h"

/// Return true iff two squares in a puzzle are in the same row/column/box.
bool intersects(puzzle_t* puzzle, size_t square1_idx, size_t square2_idx);

/// Recalculate the candidates for a given square in a puzzle, ignoring any
/// previous candidates for that square.
void find_square_candidates(puzzle_t* puzzle, size_t square_idx);

/// Update a given square in the puzzle to have the given value, and recalculate
/// candidates where relevant.
void add_value(puzzle_t* puzzle, size_t square_idx, int value);

/// Update a given square in the puzzle to be empty, and recalculate candidates
/// where relevant.
void remove_value(puzzle_t* puzzle, size_t square_idx);

size_t get_position_along_dimension(
    puzzle_t* puzzle,
    size_t square_idx,
    size_t dimention_idx
);

void print_state(puzzle_t* puzzle);

int read_puzzle(const char* filename, puzzle_t* puzzle);

#endif // !HELPERS_H
