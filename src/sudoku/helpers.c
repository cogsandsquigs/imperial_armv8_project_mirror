#define _GNU_SOURCE
#include "include/sudoku/helpers.h"
#include "include/sudoku/puzzle.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

bool intersects(puzzle_t* puzzle, size_t square1_idx, size_t square2_idx) {
    int row1  = square1_idx / puzzle->side_length;
    int row2  = square2_idx / puzzle->side_length;
    int col1  = square1_idx % puzzle->side_length;
    int col2  = square2_idx % puzzle->side_length;
    int brow1 = row1 / puzzle->box_height;
    int brow2 = row2 / puzzle->box_height;
    int bcol1 = col1 / puzzle->box_width;
    int bcol2 = col2 / puzzle->box_width;
    return (row1 == row2) || (col1 == col2) ||
           (brow1 == brow2 && bcol1 == bcol2);
}

void update_square_candidates(puzzle_t* puzzle, size_t square_idx) {
    for (size_t c = 0; c < puzzle->side_length; c++) {
        puzzle->squares[square_idx].candidates[c] = true;
    }
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (intersects(puzzle, square_idx, i) && !puzzle->squares[i].is_empty) {
            puzzle->squares[square_idx]
                .candidates[puzzle->squares[i].value - 1] = false;
        }
    }
}

void add_value(puzzle_t* puzzle, size_t square_idx, int value) {
    puzzle->squares[square_idx].value    = value;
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

void print_state(puzzle_t* puzzle) {
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if ((i % puzzle->side_length) == 0 && i != 0) {
            printf("\n");
        }

        if (puzzle->squares[i].is_empty) {
            printf(". ");
        } else {
            printf("%d ", puzzle->squares[i].value);
        }
    }
}

int read_puzzle(const char* filename, puzzle_t* puzzle) {
    // Open file
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    puzzle->difficulty    = EASY; // Default difficulty
    puzzle->squares       = calloc(81, sizeof(square_t));
    puzzle->side_length   = 9;
    puzzle->_squares_size = 81;
    puzzle->box_width     = 3;
    puzzle->box_height    = 3;

    size_t i              = 0; // Index for squares
    bool guessed_sidelen  = false;
    char* line            = nullptr;
    size_t line_size      = 0;

    while (getline(&line, &line_size, f) != -1) {
        char* word = strtok(line, " \r\n");
        while (word != nullptr) {
            if (strcmp(word, ".") == 0) {
                puzzle->squares[i].is_empty = true; // Empty square
                puzzle->squares[i].value    = 0;
                puzzle->squares[i].candidates =
                    calloc(puzzle->side_length, sizeof(bool));
                i++;
            } else {
                int val                     = atoi(word);
                puzzle->squares[i].is_empty = false; // Filled square
                puzzle->squares[i].value    = val;   // Convert char to int
                puzzle->squares[i].candidates =
                    calloc(puzzle->side_length, sizeof(bool));
                i++;
            }

            word = strtok(nullptr, " \r\n");
        }

        // End of line
        if (!guessed_sidelen) {
            guessed_sidelen = true; // Don't re-guess side length

            void* tmp_ptr = realloc(puzzle->squares, i * i * sizeof(square_t));

            if (tmp_ptr == nullptr) {
                fprintf(stderr, "Memory allocation failed.\n");
                return -1;
            }

            puzzle->squares       = tmp_ptr;
            puzzle->side_length   = i;
            puzzle->_squares_size = i * i;
            for (size_t j = 0; j < 9; j++) {
                puzzle->squares[j].candidates =
                    calloc(puzzle->side_length, sizeof(bool));
            }
        }
    }

    // Close file
    fclose(f);
    return 0;
}
