#include "include/sudoku/helpers.h"
#include "include/sudoku/puzzle.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

// i dont really want to delete these rn, but i dont think we are gonna end up
// using them

/*// helper function
size_t compute_index(puzzle_t* puzzle, size_t* indexes) {
    size_t result = indexes[0];
    for (size_t i = 1; i < puzzle->dimension; i++) {
        result *= puzzle->_size;
        result += indexes[i];
    }
    return result;
}

size_t get_position_along_dimension(
    puzzle_t* puzzle,
    size_t square_idx,
    size_t dimension_idx
) {
    if (dimension_idx > puzzle->dimension) {
        PANIC("function misused");
    }
    return (square_idx / spow(puzzle->_size, dimension_idx)) % puzzle->_size;
}

size_t get_box_position_along_dimension(
    puzzle_t* puzzle,
    size_t square_idx,
    size_t dimension_idx
) {
    if (dimension_idx > puzzle->dimension) {
        PANIC("function misused");
    }
    return get_position_along_dimension(puzzle, square_idx, dimension_idx) /
           puzzle->side_lengths[dimension_idx];
}

size_t get_box_index(puzzle_t* puzzle, size_t square_idx) {
    size_t result = get_box_position_along_dimension(puzzle, square_idx, 0);
    for (size_t i = 1; i < puzzle->dimension; i++) {
        result *= puzzle->side_lengths[i - 1];
        result += get_box_position_along_dimension(puzzle, square_idx, i);
    }
    return result;
}*/

bool intersects(puzzle_t *puzzle, size_t square1_idx, size_t square2_idx) {
    int row1 = square1_idx / puzzle->side_length;
    int row2 = square2_idx / puzzle->side_length;
    int col1 = square1_idx % puzzle->side_length;
    int col2 = square2_idx % puzzle->side_length;
    return (
        row1 == row2
    ) || (
        col1 == col2
    ) || ( // calculating the box number
        puzzle->side_length * (row1 / 
            (puzzle->side_length / puzzle->box_height))
            - (puzzle->side_length - 1)
            + (col1 / (puzzle->side_length / puzzle->box_width))
        == puzzle->side_length * (row2 / 
            (puzzle->side_length / puzzle->box_width))
            - (puzzle->side_length - 1)
            + (col2 / (puzzle->side_length / puzzle->box_width))
    );
}

void update_square_candidates(puzzle_t* puzzle, size_t square_idx) {
    for (size_t c = 0; c < puzzle->side_length; c++) {
        puzzle->squares[square_idx].candidates[c] = true;
    }
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (
            intersects(puzzle, square_idx, i)
            && !puzzle->squares[i].is_empty
        ) {
            puzzle->squares[square_idx]
                .candidates[puzzle->squares[i].value - 1] 
                = false;
        }
    }
}

void add_value(puzzle_t* puzzle, size_t square_idx, int value) {
    puzzle->squares[square_idx].value = value;
    puzzle->squares[square_idx].is_empty = false;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (intersects(puzzle, square_idx, i)) {
            update_square_candidates(puzzle, i);
        }
    }
}

void remove_value(puzzle_t* puzzle, size_t square_idx) {
    puzzle->squares[square_idx].is_empty = true;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (intersects(puzzle, square_idx, i)) {
            update_square_candidates(puzzle, i);
        }
    }
}

void print_state(puzzle_t *puzzle) {
    size_t row_count = 0;
    size_t col_count = 0;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        row_count = (i / puzzle->_squares_size) + 1;
        col_count = (i % puzzle->_squares_size) + 1;
        if (puzzle->squares[i].is_empty) {
            printf(". ");
        }
        else {
            printf("%d ", puzzle->squares[i].value);
        }
        if (
            col_count % puzzle->box_width == 0
            && col_count != puzzle->side_length
        ) {
            printf("| ");
        }
        if (col_count == puzzle->side_length) {
            printf("\n");
            if (row_count % puzzle->box_height == 0) {
                for (
                    size_t j = 0; 
                    j < (puzzle->side_length 
                        + (puzzle->side_length / puzzle->box_width)); 
                    j++
                ) {
                    printf("--");
                }
                printf("\n");
            }
        }
    }
}
