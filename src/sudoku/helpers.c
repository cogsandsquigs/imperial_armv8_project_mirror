#include "include/sudoku/helpers.h"
#include "common/errors.h"
#include "common/math.h"
#include "include/sudoku/puzzle.h"
#include <stdarg.h>
#include <stdlib.h>

// helper function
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
}

void update_square_candidates(puzzle_t* puzzle, size_t square_idx) {
    bool* candidates = puzzle->squares[square_idx].candidates;
    for (size_t i = 0; i < puzzle->_size; i++) {
        candidates[i] = true;
    }
    // pick a dimension. hold it the same, and then check the others along the
    // same place
    //
    // this makes it O(dim * (size ^ (dim - 1))) instead of O(size ^ dim),
    // so better when dim < size; which i hope is true else what puzzle are you
    // solvin
    size_t max_iter  = spow(puzzle->_size, puzzle->dimension - 1);
    size_t* location = malloc(sizeof(size_t) * puzzle->dimension);
    for (size_t dim = 0; dim < puzzle->dimension; dim++) {
        for (size_t idx = 0; idx < max_iter; idx++) {
            // build the location
            for (size_t i = 0; i < puzzle->dimension; i++) {
                if (i == dim) {
                    location[i] =
                        get_position_along_dimension(puzzle, square_idx, dim);
                    continue;
                }
                location[i] = idx % puzzle->dimension;
                idx /= puzzle->_size;
            }
            size_t idx = compute_index(puzzle, location);
            if (idx == square_idx) {
                continue;
            }
            // check the square
            square_t square = puzzle->squares[idx];
            if (!square.is_empty) {
                candidates[square.value] = false;
            }
        }
    }

    // get the position of the first square in the box
    size_t* box_base_loc = malloc(sizeof(size_t) * puzzle->dimension);
    for (size_t i = 0; i < puzzle->dimension; i++) {
        box_base_loc[i] =
            get_box_position_along_dimension(puzzle, square_idx, i) *
            puzzle->side_lengths[i];
    }

    // test the other squares in this box
    for (size_t sub_idx = 0; sub_idx < puzzle->_size; sub_idx++) {
        // weird variable-base-logic would be so nice to have
        // decompose to location
        size_t curr_sub_idx = sub_idx;
        for (size_t dim = 0; dim < puzzle->dimension; dim++) {
            location[dim] =
                (curr_sub_idx % puzzle->side_lengths[dim]) + box_base_loc[dim];
            curr_sub_idx /= puzzle->side_lengths[dim];
        }
        // check square
        size_t idx = compute_index(puzzle, location);
        if (idx == square_idx) {
            continue;
        }
        square_t square = puzzle->squares[idx];
        if (!square.is_empty) {
            candidates[square.value] = false;
        }
    }

    // cool! free our memory
    free(location);
    free(box_base_loc);
}
