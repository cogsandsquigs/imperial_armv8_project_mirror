#include "sudoku/components.h"
#include "common/utils.h"
#include "sudoku/tui.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// border-box {{{

size_t border_box_min_xsize(screen_t* screen, component_t* self) {
    component_t* child = ((component_t*)(self->data));
    if (child == nullptr) {
        return 2;
    }
    return 2 + child->min_xsize(screen, child);
}

size_t border_box_min_ysize(screen_t* screen, component_t* self) {
    component_t* child = ((component_t*)(self->data));
    if (child == nullptr) {
        return 2;
    }
    return 2 + child->min_ysize(screen, child);
}

uint8_t border_box_expandability_x(screen_t* screen, component_t* self) {
    component_t* child = ((component_t*)(self->data));
    if (child == nullptr) {
        return 0;
    }
    return child->expandability_x(screen, child);
}

uint8_t border_box_expandability_y(screen_t* screen, component_t* self) {
    component_t* child = ((component_t*)(self->data));
    if (child == nullptr) {
        return 0;
    }
    return child->expandability_y(screen, child);
}

void border_box_render(
    screen_t* screen,
    component_t* self,
    size_t xloc,
    size_t width,
    size_t yloc,
    size_t height
) {
    move_cursor_to(xloc, yloc);
    printf("╭");
    for (size_t i = 2; i < width; i++) {
        printf("─");
    }
    printf("╮");
    for (size_t i = 1; i < height - 1; i++) {
        move_cursor_to(xloc, yloc + i);
        printf("│");
        move_cursor_to(xloc + width - 1, yloc + i);
        printf("│");
    }
    move_cursor_to(xloc, yloc + height - 1);
    printf("╰");
    for (size_t i = 2; i < width; i++) {
        printf("─");
    }
    printf("╯");
    component_t* child = ((component_t*)(self->data));
    if (child == nullptr) {
        return;
    }
    child->render(screen, child, xloc + 1, width - 2, yloc + 1, height - 2);
}

void border_box_deallocate(screen_t* screen, component_t* self) {
    component_t* child = ((component_t*)(self->data));
    if (child != nullptr) {
        child->deallocate(screen, child);
        free(child);
    }
}

int border_box_accept_input(
    screen_t* screen,
    component_t* self,
    input_t* input
) {
    component_t* child = ((component_t*)(self->data));
    if (child != nullptr) {
        return child->accept_input(screen, child, input);
    }
    return 1;
}

void new_border_box(component_t* output, component_t* child) {
    output->min_xsize       = border_box_min_xsize;
    output->min_ysize       = border_box_min_ysize;
    output->expandability_x = border_box_expandability_x;
    output->expandability_y = border_box_expandability_y;
    output->render          = border_box_render;
    output->deallocate      = border_box_deallocate;
    output->accept_input    = border_box_accept_input;
    output->data            = child;
}

// }}}

// fixed_text_box {{{

typedef struct fixed_text_box_data {
    // a sequence of null-term'd lines, each not longer than width
    char* text;
    size_t height;
    size_t width;
    // height long
    size_t* skips;
} fixed_text_box_data_t;

size_t fixed_text_box_min_xsize(screen_t* screen, component_t* self) {
    return ((fixed_text_box_data_t*)self->data)->width;
}

size_t fixed_text_box_min_ysize(screen_t* screen, component_t* self) {
    return ((fixed_text_box_data_t*)self->data)->height;
}

uint8_t fixed_text_box_expandability_x(screen_t* screen, component_t* self) {
    return 0;
}

uint8_t fixed_text_box_expandability_y(screen_t* screen, component_t* self) {
    return 0;
}

void fixed_text_box_render(
    screen_t* screen,
    component_t* self,
    size_t xloc,
    size_t width,
    size_t yloc,
    size_t height
) {
    fixed_text_box_data_t* data = self->data;
    char* text                  = data->text;
    for (size_t i = 0; i < height; i++) {
        move_cursor_to(xloc, yloc + i);
        printf("%s\n", text);
        text += data->skips[i] + 1;
    }
}

void fixed_text_box_deallocate(screen_t* screen, component_t* self) {
    fixed_text_box_data_t* data = self->data;
    free(data->text);
    free(data->skips);
    free(data);
}

int fixed_text_box_accept_input(
    screen_t* screen,
    component_t* self,
    input_t* input
) {
    return 1;
}

void new_fixed_text_box(component_t* output, char* input) {
    fixed_text_box_data_t* data = malloc(sizeof(fixed_text_box_data_t));
    output->data                = data;
    output->render              = fixed_text_box_render;
    output->expandability_x     = fixed_text_box_expandability_x;
    output->expandability_y     = fixed_text_box_expandability_y;
    output->min_xsize           = fixed_text_box_min_xsize;
    output->min_ysize           = fixed_text_box_min_ysize;
    output->deallocate          = fixed_text_box_deallocate;
    output->accept_input        = fixed_text_box_accept_input;

    // setup data
    data->text   = input;
    data->height = *input == '\0' ? 0 : 1;
    // get height
    for (char* curr = input; *curr; curr++) {
        if (*curr == '\n') {
            data->height++;
        }
    }
    data->skips       = malloc(data->height * sizeof(size_t));
    data->width       = 0;
    size_t curr_width = 0;
    size_t curr_line  = 0;
    for (char* curr = input; *curr;) {
        if (*curr == '\n') {
            *curr                  = '\0';
            data->skips[curr_line] = curr_width;
            data->width            = max(data->width, curr_width);
            curr_width             = 0;
            curr_line++;
            curr++;
        } else {
            size_t skip = char_size_utf8(*curr);
            curr_width += skip;
            curr += skip;
        }
    }
    data->skips[data->height - 1] = curr_width;
    data->width                   = max(data->width, curr_width);
}

// }}}

// expanding_text_box {{{

typedef struct expanding_text_box_data {
    // a sequence of null-term'd lines, each not longer than width
    char* text;
    size_t height;
    size_t width;
    // height long
    size_t* skips;
} expanding_text_box_data_t;

size_t expanding_text_box_min_xsize(screen_t* screen, component_t* self) {
    return ((expanding_text_box_data_t*)self->data)->width;
}

size_t expanding_text_box_min_ysize(screen_t* screen, component_t* self) {
    return ((expanding_text_box_data_t*)self->data)->height;
}

uint8_t
expanding_text_box_expandability_x(screen_t* screen, component_t* self) {
    return 255;
}

uint8_t
expanding_text_box_expandability_y(screen_t* screen, component_t* self) {
    return 255;
}

void expanding_text_box_render(
    screen_t* screen,
    component_t* self,
    size_t xloc,
    size_t width,
    size_t yloc,
    size_t height
) {
    expanding_text_box_data_t* data = self->data;
    char* text                      = data->text;
    for (size_t i = 0; i < data->height; i++) {
        move_cursor_to(xloc, yloc + i);
        printf("%s\n", text);
        text += data->skips[i] + 1;
    }
}

void expanding_text_box_deallocate(screen_t* screen, component_t* self) {
    expanding_text_box_data_t* data = self->data;
    free(data->text);
    free(data->skips);
    free(data);
}

int expanding_text_box_accept_input(
    screen_t* screen,
    component_t* self,
    input_t* input
) {
    return 1;
}

void new_expanding_text_box(component_t* output, char* input) {
    expanding_text_box_data_t* data = malloc(sizeof(expanding_text_box_data_t));
    output->data                    = data;
    output->render                  = expanding_text_box_render;
    output->expandability_x         = expanding_text_box_expandability_x;
    output->expandability_y         = expanding_text_box_expandability_y;
    output->min_xsize               = expanding_text_box_min_xsize;
    output->min_ysize               = expanding_text_box_min_ysize;
    output->deallocate              = expanding_text_box_deallocate;
    output->accept_input            = expanding_text_box_accept_input;

    // setup data
    data->text   = input;
    data->height = *input == '\0' ? 0 : 1;
    // get height
    for (char* curr = input; *curr; curr++) {
        if (*curr == '\n') {
            data->height++;
        }
    }
    data->skips       = malloc(data->height * sizeof(size_t));
    data->width       = 0;
    size_t curr_width = 0;
    size_t curr_line  = 0;
    for (char* curr = input; *curr;) {
        if (*curr == '\n') {
            *curr                  = '\0';
            data->skips[curr_line] = curr_width;
            data->width            = max(data->width, curr_width);
            curr_width             = 0;
            curr_line++;
            curr++;
        } else {
            size_t skip = char_size_utf8(*curr);
            curr_width += skip;
            curr += skip;
        }
    }
    data->skips[data->height - 1] = curr_width;
    data->width                   = max(data->width, curr_width);
}

// }}}
