#include "sudoku/generate.h"
#include "sudoku/helpers.h"
#include "sudoku/puzzle.h"
#include "sudoku/solve.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, const char** argv) {
    if (argc > 1 && strcmp(argv[1], "generate") == 0) {
        size_t side_length      = (size_t)strtol(argv[3], nullptr, 10);
        difficulty_t difficulty = EASY;
        if (strcmp(argv[2], "easy") == 0) {
            difficulty = EASY;
        } else if (strcmp(argv[2], "medium") == 0) {
            difficulty = MEDIUM;
        } else if (strcmp(argv[2], "hard") == 0) {
            difficulty = HARD;
        } else if (strcmp(argv[2], "expert") == 0) {
            difficulty = EXPERT;
        } else {
            fprintf(stderr, "Unknown difficulty: %s\n", argv[2]);
            return 1;
        }

        srand(time(nullptr));
        puzzle_t puzzle = generate_puzzle(difficulty, side_length);
        print_state(&puzzle);

        // Free the puzzle
        for (size_t i = 0; i < puzzle._squares_size; i++) {
            free(puzzle.squares[i].candidates);
        }
        free(puzzle.squares);

    } else if (argc > 1 && strcmp(argv[1], "solve") == 0) {

        puzzle_t puzzle = {0};
        if (read_puzzle(argv[2], &puzzle) != 0) {
            return -1;
        }
        print_state(&puzzle);

        puzzle_solutions_t sols = solve_puzzle(&puzzle);
        if (sols.solutions_size == 0) {
            printf("No solution found.\n");
        } else if (sols.solutions_size == 1) {
            printf("Unique solution found:\n");
            print_state(&sols.solutions[0]);
        } else {
            printf("Multiple solutions found:\n");
            for (size_t i = 0; i < sols.solutions_size; i++) {
                printf("Solution %zu:\n", i + 1);
                print_state(&sols.solutions[i]);
                printf("\n");
            }
        }

    } else {
        exit(fprintf(stderr, "Usage: %s [generate|solve]\n", argv[0]));
    }
    return 0;
}
