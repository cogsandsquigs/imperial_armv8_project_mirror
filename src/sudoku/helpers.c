#include "include/sudoku/helpers.h"
#include "include/sudoku/puzzle.h"

static void remove_array_elem(
    square_value_t* arr, 
    uint4_t size, 
    square_value_t remove
) {
    bool found = false;
    for (uint4_t i = 0; i < size; i++) {
        if (found) {
            arr[i - 1] = arr[i];
        }
        if (arr[i] == remove) {
            found = true;
        }
    }
    if (found) {
        size--;
    }
}

void find_square_candidates(puzzle_t puzzle, square_t *square) {
    square_value_t newcs[9] = {ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
    uint4_t newsize = 9;
    for (
        square_t *s = puzzle.squares;
        s < puzzle.squares + puzzle.squares_size;
        s += 1
    ) {
        if (
            s->row == square->row
            || s->column == square->column
            || s->box == square->box
        ) {
            if (!s->is_empty) {
                remove_array_elem(newcs, newsize, s->value);
            }
        }
    }
}
