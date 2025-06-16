#ifndef PUZZLE_H
#define PUZZLE_H

#include "common/bitints.h"

typedef enum difficulty {
    EASY,
    MEDIUM,
    HARD,
    EXPERT
} difficulty_t;

/// A square can take the value of any digit 1-9.
/// Square emptiness is instead defined by a boolean in square_t.
typedef enum square_value {
    ONE,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE
} square_value_t;

typedef square_value_t square_row_t;
typedef square_value_t square_column_t;
typedef square_value_t square_box_t;

/// An individual square of a sudoku puzzle.
/// When marked as empty (is_empty), the value field is arbitrary.
/// The candidates array denotes all possible values the square could take.
/// row, column and box denote which row/column/box of the puzzle the square
/// belongs to.
/// Rows are numbered 1-9 from top to bottom.
/// Columns are numbered 1-9 from left to right.
/// Boxes are numbered 1-9 starting from the top left and going through each
/// row of boxes left to right.
typedef struct square {
    bool is_empty;
    square_value_t value;
    square_value_t* candidates;
    uint4_t candidates_size; // this should never exceed 9
    square_row_t row;
    square_column_t column;
    square_box_t box;
} square_t;

/// A sudoku puzzle, which should have 81 squares.
/// The array may not be in order, but the visual representation can be
/// constructed based on the row and column of each square.
typedef struct puzzle {
    difficulty_t difficulty;
    square_t* squares;
    uint7_t squares_size; // should always be 81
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
