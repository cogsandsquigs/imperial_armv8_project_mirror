#include "common/errors.h"
#include "sudoku/components.h"
#include "sudoku/tui.h"
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdio_ext.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/// TODO: free() all the mallocs used in puzzle_t generation
/// TODO: call srand() so that generate_puzzle() will be seeded

component_t* root;
screen_t screen;

void solve_puzzle() {}

// this is probably ub, however, skill issue
void sigwinch_handler(int signo) {
    if (signo == SIGWINCH) {
        write_sizes(&screen);
        // re-render
        root->render(&screen, root, 0, screen.width, 0, screen.height);
    }
}

int main(int argc, const char** argv) {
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
    __fpurge(stdin);
    input_t input = read_input(stdin);
    while ((int)input.is_utf8 || input.functional_key != KEY_ESCAPE) {
        root->accept_input(&screen, root, &input);
        input = read_input(stdin);
        render_as_root(root, &screen);
    }
    tui_deinit();
    return 0;
}
