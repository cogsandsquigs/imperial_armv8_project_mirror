#ifndef SUDOKU_COMPONENTS_H
#define SUDOKU_COMPONENTS_H

#include "sudoku/tui.h"

typedef struct component component_t;
typedef struct component {
    size_t (*min_xsize)(screen_t*, component_t*);
    size_t (*min_ysize)(screen_t*, component_t*);
    // on a scale of 0 to 255, how willing are you to accept more space?
    // 0 promises you will be exactly min_size() big
    uint8_t (*expandability_x)(screen_t*, component_t*);
    uint8_t (*expandability_y)(screen_t*, component_t*);
    // you have space, now draw!
    // (0, 0) is top-left
    void (*render)(
        screen_t*,
        component_t*,
        size_t xloc,
        size_t width,
        size_t yloc,
        size_t height
    );
    // time's up. deallocate all data you _used_, but not yourself
    void (*deallocate)(screen_t*, component_t*);
    // accept my input
    // or like. if you don't really want to handle it, you can return 1
    int (*accept_input)(
        screen_t* screen,
        component_t* component,
        input_t* input
    );
    // user-defined data
    void* data;
} component_t;

// takes ownership
void new_border_box(component_t* output, component_t* child);

// takes ownership
void new_fixed_text_box(component_t* output, char* input);

// takes ownership
void new_expanding_text_box(component_t* output, char* input);

void render_as_root(component_t* component, screen_t* screen);

#endif // !SUDOKU_COMPONENTS_H
