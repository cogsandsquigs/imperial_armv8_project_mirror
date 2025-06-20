#ifndef GENERATE_H
#define GENERATE_H

#include "puzzle.h"

puzzle_t initialise_puzzle(difficulty_t difficulty, size_t side_length);

/// Generate a puzzle_t of the given difficulty.
/// Difficulty is to be determined by the average number of candidates per
/// empty cell, with a lower average corresponding to a lower difficulty.
puzzle_t generate_puzzle(difficulty_t difficulty, size_t side_length);

void calculate_box_size(puzzle_t* puzzle);
#endif // !GENERATE_H
