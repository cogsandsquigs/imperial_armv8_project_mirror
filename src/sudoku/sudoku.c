#include "sudoku/helpers.h"
#include "sudoku/puzzle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

puzzle_t* read_puzzle(const char* filename) {
    // Open file
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return nullptr;
    }

    // Read the puzzle
    char c              = '\0';
    int i               = 0;
    puzzle_t* puzzle    = malloc(sizeof(puzzle_t));
    puzzle->difficulty  = EASY; // Default difficulty
    puzzle->squares     = calloc(81, sizeof(square_t));
    puzzle->side_length = 9;

    while (fscanf(f, "%c", &c) > 0) {
        if (c == '\n' || c == ' ' || c == '\r') {
            continue; // Skip whitespace
        }

        if (c == '.') {
            puzzle->squares[i].is_empty   = true; // Empty square
            puzzle->squares[i].value      = 0;
            puzzle->squares[i].candidates = calloc(9, sizeof(bool));
        }

        if (c >= '1' && c <= '9') {
            puzzle->squares[i].is_empty   = false;   // Filled square
            puzzle->squares[i].value      = c - '0'; // Convert char to int
            puzzle->squares[i].candidates = calloc(9, sizeof(bool));
        } else {
            fprintf(stderr, "Invalid character in puzzle: %c\n", c);
            free(puzzle->squares);
            free(puzzle);
            fclose(f);
            return nullptr;
        }
    }

    // Close file
    fclose(f);
    return nullptr;
}

int main(int argc, const char** argv) {
    if (argc > 1 && strcmp(argv[1], "generate") == 0) {
        puzzle_t* puzzle = read_puzzle(argv[2]);
        print_state(puzzle);
    } else if (argc > 1 && strcmp(argv[1], "solve") == 0) {
    } else {
        exit(fprintf(stderr, "Usage: %s [generate|solve]\n", argv[0]));
    }
    return 0;
}
