#define _GNU_SOURCE
#include "include/sudoku/helpers.h"
#include "include/sudoku/generate.h"
#include "include/sudoku/puzzle.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    size_t digits = floor(log10((double)puzzle->side_length + (double)1)) + 1;
    for (size_t i = 1; i <= puzzle->_squares_size; i++) {
        size_t padding = 0;
        if (puzzle->squares[i - 1].is_empty) {
            printf(" . ");
            padding = digits - 1;
        } else {
            size_t digits_curr =
                puzzle->squares[i - 1].value
                    ? floor(log10((double)puzzle->squares[i - 1].value)) + 1
                    : 1;
            padding = digits - digits_curr;
            printf(" %d ", puzzle->squares[i - 1].value);
        }
        for (size_t j = 0; j < padding; j++) {
            printf(" ");
        }
        if (i % puzzle->box_width == 0 && i % puzzle->side_length != 0) {
            printf("│");
        } else if (i % puzzle->side_length == 0 && i != puzzle->_squares_size) {
            printf("\n");
            size_t row_idx = (i / puzzle->side_length);
            int is_divider = row_idx % puzzle->box_height == 0 &&
                             row_idx != (puzzle->side_length);
            for (size_t j = 1; j <= puzzle->side_length - 1; j++) {
                for (size_t k = 0; k < digits + 2; k++) {
                    printf(is_divider ? "─" : " ");
                }
                if (j % puzzle->box_width == 0) {
                    printf(is_divider ? "┼" : "│");
                } else {
                    printf(is_divider ? "─" : " ");
                }
            }
            for (size_t k = 0; k < digits + 2; k++) {
                printf(is_divider ? "─" : " ");
            }
            printf("\n");
        } else {
            printf(" ");
        }
    }
    printf("\n");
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
            if (strcmp(word, "│") == 0) {
                word = strtok(nullptr, " \r\n");
                continue;
            }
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
            calculate_box_size(puzzle);
            for (size_t j = 0; j < 9; j++) {
                puzzle->squares[j].candidates =
                    calloc(puzzle->side_length, sizeof(bool));
            }
        }
        // skip next "blank" line
        getline(&line, &line_size, f);
    }

    // Close file
    fclose(f);
    return 0;
}
