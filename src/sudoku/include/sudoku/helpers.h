#ifndef EXT_HELPERS_H
#define EXT_HELPERS_H

#include "puzzle.h"

/// Recalculate the candidates for a given square in a puzzle, ignoring any
/// previous candidates for that square.
void find_square_candidates(puzzle_t puzzle, square_t* square);

/// Update a given square in the puzzle to have the given value, and recalculate
/// candidates where relevant.
void add_value(puzzle_t puzzle, square_t* square, square_value_t value);

/// Update a given square in the puzzle to be empty, and recalculate candidates
/// where relevant.
void remove_value(puzzle_t puzzle, square_t* square);

#endif // !HELPERS_H
