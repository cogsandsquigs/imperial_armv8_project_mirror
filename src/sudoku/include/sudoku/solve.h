#ifndef SOLVE_H
#define SOLVE_H

#include "puzzle.h"

/// Given a puzzle, return an array of solutions (completed puzzle_t).
/// Where there are multiple solutions, we do not care about all of the
/// solutions or how many there are, except for the fact there are multiple.
/// Therefore, discard anything after the second solution found and just return
/// the array of two solutions.
puzzle_solutions_t solve_puzzle(puzzle_t* initial);

#endif // !SOLVE_H
