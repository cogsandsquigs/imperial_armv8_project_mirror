#include "include/sudoku/generate.h"
#include "include/sudoku/helpers.h"
#include "include/sudoku/puzzle.h"
#include "include/sudoku/solve.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/// Return the number of empty squares in the given puzzle.
static int num_empty_squares(puzzle_t* puzzle) {
    int n = 0;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (puzzle->squares[i].is_empty) {n++;}
    }
    return n;
}

/// Check puzzle difficulty based on average number of candidates in free cells.
/// For smaller puzzles where a harder difficulty is physically impossible to
/// generate, reassign the difficulty to a lower one which is possible.
// yes magic numbers are used, but their values should be the same for any
// given puzzle size, and it would be overkill to declare them all
static bool matches_difficulty(puzzle_t* puzzle, difficulty_t difficulty) {
    float avg_candidates = 0;
    float total_empty    = 0;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (puzzle->squares[i].is_empty) {
            total_empty++;
            for (size_t c = 0; c < puzzle->side_length; c++) {
                if (puzzle->squares[i].candidates[c]) {
                    avg_candidates++;
                }
            }
        }
    }
    avg_candidates /= total_empty;

    // harder puzzles cannot be generated for smaller sizes, so just generate
    // an easier one to prevent stalling
    if (puzzle->side_length <= 5) {
        difficulty = EASY;
    }
    else if (puzzle->side_length <= 7 && difficulty > MEDIUM) {
        difficulty = MEDIUM;
    }

    switch (difficulty) {
        case EASY: {
            return avg_candidates < 2.5 
            && num_empty_squares(puzzle) > ((float)puzzle->_squares_size / 2.5);
        }
        case MEDIUM: {
            return 2.5 <= avg_candidates && avg_candidates < 3.5;
        }
        case HARD: {
            return 3.5 <= avg_candidates && avg_candidates < 5;
        }
        default: {
            return false;
        }
    }
}

/// Calculate a suitable box width & height given a puzzle's side length; update
/// the puzzle to have said box dimensions.
/// Tries to keep the box as close to a geometric square as possible.
static void calculate_box_size(puzzle_t* puzzle) {
    for (size_t box_height = (puzzle->side_length / 2) + 1; box_height > 0;
         box_height--) {
        if (puzzle->side_length % box_height == 0) {
            puzzle->box_height = box_height;
            puzzle->box_width  = puzzle->side_length / box_height;
            break;
        }
    }
}

/// Return the number of squares in the given puzzle which do not have a value.
static size_t num_free_squares(puzzle_t* puzzle) {
    size_t free = 0;
    for (size_t i = 0; i < puzzle->_squares_size; i++) {
        if (puzzle->squares[i].is_empty) {
            free++;
        }
    }
    return free;
}

/// Check if any of the given node's children correspond to the given move.
static bool
move_exists_in_children(tree_node_t* parent, size_t square, size_t value) {
    for (size_t i = 0; i < parent->children_size; i++) {
        if (parent->children[i].square == square &&
            parent->children[i].value == value) {
            return true;
        }
    }
    return false;
}

/// Traverse the given tree in DFS, freeing the memory used by each node.
void clear_tree(tree_node_t* root) {
    for (size_t i = 0; i < root->children_size; i++) {
        clear_tree(&root->children[i]);
    }
    free(root->children);
}

/// Create an empty square_t for a puzzle of the given side length.
static square_t initialise_square(size_t side_length) {
    bool* cs = malloc(side_length * sizeof(bool));
    for (size_t i = 0; i < side_length; i++) {
        cs[i] = true;
    }
    return (square_t){.is_empty = true, .candidates = cs};
}

/// Create an empty puzzle_t of the given side length.
puzzle_t initialise_puzzle(difficulty_t difficulty, size_t side_length) {
    square_t* squares = malloc(side_length * side_length * sizeof(square_t));
    for (size_t s = 0; s < side_length * side_length; s++) {
        squares[s] = initialise_square(side_length);
    }
    puzzle_t puzzle = {
        .difficulty    = difficulty,
        .squares       = squares,
        .side_length   = side_length,
        ._squares_size = side_length * side_length,
    };
    calculate_box_size(&puzzle);
    return puzzle;
}

/// Insert puzzle->side_length random values into puzzle.
static void insert_starting_values(puzzle_t* puzzle) {
    for (size_t i = 0; i < puzzle->side_length; i++) {
        int square = rand() % puzzle->_squares_size;
        int val    = (rand() % puzzle->side_length) + 1;
        while (
            !puzzle->squares[square].is_empty 
            || !puzzle->squares[square].candidates[val - 1]
            )
        {
            square = rand() % puzzle->_squares_size;
            val    = (rand() % puzzle->side_length) + 1;
        }
        add_value(puzzle, square, val);
    }
}

/// Use a WFC-style algorithm to generate a puzzle_t with the given properties.
puzzle_t generate_puzzle(difficulty_t difficulty, size_t side_length) {

    puzzle_t puzzle         = initialise_puzzle(difficulty, side_length);
    insert_starting_values(&puzzle);

    // use solver to get a valid complete puzzle
    puzzle_solutions_t sols = solve_puzzle(&puzzle);
    while (sols.solutions_size == 0) {
        for (size_t i = 0; i < puzzle._squares_size; i++) {
            remove_value(&puzzle, i);
        }
        insert_starting_values(&puzzle);
        sols = solve_puzzle(&puzzle);
    }

    // copy solution values into the puzzle (avoid having to malloc again)
    for (size_t i = 0; i < puzzle._squares_size; i++) {
        add_value(&puzzle, i, sols.solutions[0].squares[i].value);
    }

    // initialise tree for backtracking
    tree_node_t root        = {
               .exhausted     = false,
               .max_branches  = puzzle._squares_size,
               .children      = malloc(sizeof(tree_node_t)),
               .children_size = 0
    };
    tree_node_t* current_node = &root;

    // remove values until constraints met
    while (sols.solutions_size != 1 ||
           !matches_difficulty(&puzzle, difficulty)) {

        // remove a value from a filled square which has not yet been tried
        int square = rand() % puzzle._squares_size;
        int val    = puzzle.squares[square].value;
        while (
            puzzle.squares[square].is_empty 
            || move_exists_in_children(current_node, square, val)
            )
        {
            square = rand() % puzzle._squares_size;
            val    = puzzle.squares[square].value;
        }
        remove_value(&puzzle, square);

        // add the move made to children of the current node
        current_node->children[current_node->children_size] =
            (tree_node_t){square,
                          val,
                          false,
                          num_free_squares(&puzzle),
                          current_node,
                          malloc(sizeof(tree_node_t)),
                          0};
        current_node->children_size++;
        current_node->children = realloc(
            current_node->children,
            (current_node->children_size + 1) * sizeof(tree_node_t)
        );

        // within the tree, move to that new child
        current_node = &current_node->children[current_node->children_size - 1];

        // if there are now multiple solutions, mark state as exhausted so that 
        // we don't continue from that state
        sols = solve_puzzle(&puzzle);
        if (sols.solutions_size > 1) {
            current_node->exhausted = true;
        }

        // backtrack until we reach a state that is not exhausted
        while (current_node->exhausted) {
            add_value(&puzzle, current_node->square, current_node->value);
            current_node = current_node->parent;
            if (current_node->children_size == current_node->max_branches) {
                current_node->exhausted = true;
            }
        }
    }

    // free memory used by tree and return
    clear_tree(&root);
    return puzzle;
}
