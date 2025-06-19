#include <stdlib.h>
#include <stdbool.h>
#include "include/sudoku/puzzle.h"
#include "include/sudoku/helpers.h"

static bool is_valid(puzzle_t* puzzle, size_t index, int value) {
    size_t row = index / puzzle->side_length;
    size_t col = index % puzzle->side_length;
    size_t box_row_start = (row / puzzle->box_height) * puzzle->box_height;
    size_t box_col_start = (col / puzzle->box_width) * puzzle->box_width;
    for (size_t i = 0; i < puzzle->side_length; i++) {
        size_t row_index = row * puzzle->side_length + i;
        if (!puzzle->squares[row_index].is_empty &&
            puzzle->squares[row_index].value == value && row_index != index) {
            return false;
        }
        size_t col_index = i * puzzle->side_length + col;
        if (!puzzle->squares[col_index].is_empty &&
            puzzle->squares[col_index].value == value && col_index != index) {
            return false;
        }
    }
    for (size_t i = 0; i < puzzle->box_height; i++) {
        for (size_t j = 0; j < puzzle->box_width; j++) {
            size_t box_index = (box_row_start + i) * puzzle->side_length + (box_col_start + j);
            if (!puzzle->squares[box_index].is_empty &&
                puzzle->squares[box_index].value == value && box_index != index) {
                return false;
            }
        }
    }
    return true;
}
static size_t find_next_empty(puzzle_t* puzzle, size_t start_index) {
    for (size_t i = start_index; i < puzzle->_squares_size; i++) {
        if (puzzle->squares[i].is_empty) {
            return i;
        }
    }
    return puzzle->_squares_size;
}
static puzzle_t* copy_puzzle(const puzzle_t* original) {
    puzzle_t* copy = malloc(sizeof(puzzle_t));
    if (copy == NULL) return NULL;
    *copy = *original;
    copy->squares = malloc(copy->_squares_size * sizeof(square_t));
    if (copy->squares == NULL) {
        free(copy);
        return NULL;
    }
    for (size_t i = 0; i < copy->_squares_size; i++) {
        copy->squares[i] = original->squares[i];
        if (original->squares[i].candidates) {
            copy->squares[i].candidates = malloc(copy->side_length * sizeof(bool));
            if (copy->squares[i].candidates == NULL) {
                for (size_t j = 0; j < i; j++) {
                    free(copy->squares[j].candidates);
                }
                free(copy->squares);
                free(copy);
                return NULL;
            }
            for (size_t j = 0; j < copy->side_length; j++) {
                copy->squares[i].candidates[j] = original->squares[i].candidates[j];
            }
        }
    }
    return copy;
}
static void solve_recursive(puzzle_t* puzzle, puzzle_solutions_t* solutions, size_t index) {
    if (solutions->solutions_size >= 2) {
        return;
    }
    index = find_next_empty(puzzle, index);
    if (index >= puzzle->_squares_size) {
        puzzle_t* solution = copy_puzzle(puzzle);
        if (solution == NULL) return;
        solutions->solutions = realloc(solutions->solutions,
                                     (solutions->solutions_size + 1) * sizeof(puzzle_t));
        if (solutions->solutions == NULL) {
            free(solution->squares);
            free(solution);
            return;
        }
        solutions->solutions[solutions->solutions_size++] = *solution;
        free(solution);
        return;
    }
    for (int value = 1; value <= (int)puzzle->side_length; value++) {
        if (is_valid(puzzle, index, value)) {
            add_value(puzzle, index, value);  // Use helper function instead of direct assignment
            solve_recursive(puzzle, solutions, index + 1);
            remove_value(puzzle, index);      // Use helper function to undo the move
            if (solutions->solutions_size >= 2) {
                return;
            }
        }
    }
}

puzzle_solutions_t solve_puzzle(puzzle_t* initial) {
    puzzle_solutions_t solutions = { .solutions = NULL, .solutions_size = 0 };
    puzzle_t* working_copy = copy_puzzle(initial);
    if (working_copy == NULL) {
        return solutions;
    }
    solve_recursive(working_copy, &solutions, 0);
    free(working_copy->squares);
    free(working_copy);
    return solutions;
}