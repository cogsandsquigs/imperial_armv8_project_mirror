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
typedef struct puzzle {
    difficulty_t difficulty;
    square_t* squares;
    size_t side_length;
    size_t box_width;
    size_t box_height;
    // these values are calculated and cached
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

/// A tree for both generation and solving can be constructed with this struct.
/// exhausted should be set to true after all possible children have been
/// considered, or if the state in question is invalid.
typedef struct tree_node {
    size_t square;
    size_t value;
    bool exhausted;
    size_t max_branches;
    struct tree_node* parent;
    struct tree_node* children;
    size_t children_size;
} tree_node_t;

#endif // !PUZZLE_H
