#include "sudoku/generate.h"
#include "sudoku/helpers.h"
#include "sudoku/puzzle.h"
#include "sudoku/solve.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
/// TODO: free() all the mallocs used in puzzle_t generation
/// TODO: call srand() so that generate_puzzle() will be seeded

component_t* root;
screen_t screen;

// this is probably ub, however, skill issue
void sigwinch_handler(int signo) {
    if (signo == SIGWINCH) {
        write_sizes(&screen);
        // re-render
        root->render(&screen, root, 0, screen.width, 0, screen.height);
    }
}

bool exit_checker() {
    input_t input = read_input(stdin);
    if ((int)input.is_utf8 || input.functional_key != KEY_ESCAPE) {
        root->accept_input(&screen, root, &input);
        input = read_input(stdin);
        render_as_root(root, &screen);
        return true;
    }
    return false;
}

void draw_generate_tui() {
    tui_init();
    if (signal(SIGWINCH, sigwinch_handler)) {
        PANIC("can't catch sigwinch");
    }
    write_sizes(&screen);
    component_t* textbox = malloc(sizeof(component_t));
    new_expanding_text_box(textbox, strdup("hello there."));
    component_t* box1 = malloc(sizeof(component_t));
    new_border_box(box1, textbox);
    component_t* box2 = malloc(sizeof(component_t));
    new_border_box(box2, box1);
    root = box2;
    render_as_root(root, &screen);
    while (!exit_checker()) {};

    tui_deinit();
}
*/

int read_puzzle(const char* filename, puzzle_t* puzzle) {
    // Open file
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    // Read the puzzle
    char c                = (char)fgetc(f);
    int i                 = 0;
    puzzle->difficulty    = EASY; // Default difficulty
    puzzle->squares       = calloc(81, sizeof(square_t));
    puzzle->side_length   = 9;
    puzzle->_squares_size = 81;
    puzzle->box_width = 3;
    puzzle->box_height = 3;

    while (!(c == EOF || i >= 81)) {
        if (c == '\n' || c == ' ' || c == '\r') {
            c = (char)fgetc(f);
            continue; // Skip whitespace
        }

        if (c == '.') {
            puzzle->squares[i].is_empty   = true; // Empty square
            puzzle->squares[i].value      = 0;
            puzzle->squares[i].candidates = calloc(9, sizeof(bool));
            i++;
        }

        int val = c - '0';
        if (val >= 1 && val <= 9) {
            puzzle->squares[i].is_empty   = false; // Filled square
            puzzle->squares[i].value      = val;   // Convert char to int
            puzzle->squares[i].candidates = calloc(9, sizeof(bool));
            i++;
        }

        c = (char)fgetc(f);
    }

    // Close file
    fclose(f);
    return 0;
}

int main(int argc, const char** argv) {
    if (argc > 1 && strcmp(argv[1], "generate") == 0) {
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
        puzzle_t puzzle = generate_puzzle(difficulty, 9);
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
