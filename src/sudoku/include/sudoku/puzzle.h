#ifndef PUZZLE_H
#define PUZZLE_H

#include "common/bitints.h"
#include <stddef.h>

typedef enum difficulty {
    EASY   = 0,
    MEDIUM = 1,
    HARD   = 2,
    EXPERT = 3,
} difficulty_t;

/// An individual square of a sudoku puzzle.
/// When marked as empty (is_empty), the value field is arbitrary.
/// The candidates array denotes all possible values the square could take.
/// row, column and box denote which row/column/box of the puzzle the square
/// belongs to.
/// Rows are numbered 1-9 from top to bottom.
/// Columns are numbered 1-9 from left to right.
/// Boxes are numbered 1-9 starting from the top left and going through each
/// row of boxes left to right.
///
/// The length of candidates is the size of the puzzle.
typedef struct square {
    bool is_empty;
    int value;
    bool* candidates;
} square_t;

/// A sudoku puzzle, which should have 81 squares.
/// The array must be in dimension-zero-major order, i.e. squares[0] is at (0,
/// 0, 0, ...), squares[1] is at (1, 0, 0, ...), squares[size] is at (0, 1, 0,
/// ...) and more generally squares[a + b*size + c*(size^2) + d*(size^3)...] is
/// at (a, b, c, ...).
///
/// Visually, (0, 0) is in the top-left corner and proceeds
/// first left, then downwards.
///
/// dimensions defines the length of the side_lengths array, and
/// side_lengths defines the lengths of the boxes' sides, such that the overall
/// dimension is the product of the side lengths (known as size)
///
/// For instance, the classic 9x9 would have dimension = 2, and side_lengths =
/// [3, 3]
typedef struct puzzle {
    difficulty_t difficulty;
    square_t* squares;
    size_t dimension;
    size_t* side_lengths;

    // these values are calculated and cached
    size_t _size;
    size_t _squares_size;
} puzzle_t;

/// An array of solutions, to be returned by solve_puzzle().
/// We are only interested in whether a puzzle has 0, 1, or more than 1
/// solution, meaning we can discard any additional solutions, hence why
/// solutions_size does not account for any greater amount.
typedef struct puzzle_solutions {
    puzzle_t* solutions;
    uint2_t solutions_size;
} puzzle_solutions_t;

#endif // !PUZZLE_H
