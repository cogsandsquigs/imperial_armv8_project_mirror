#include "sudoku/tui.h"
#include "common/errors.h"
#include "common/utils.h"
#include "sudoku/components.h"
// #include <asm-generic/ioctls.h>
#include <ctype.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <uchar.h>
#include <unistd.h>

input_t read_kitty_key(FILE* stream) {
    // read <number>
    input_t input;
    input.modifiers      = 0;
    input.is_utf8        = false;
    input.functional_key = 0;
    int chr              = getc(stream);
    while (isdigit(chr)) {
        input.functional_key *= 10;
        input.functional_key += (input_key_t)(chr - '0');
        chr = getc(stream);
    }
    if (chr == ';') {
        // chr is the semicolon. read modifiers
        chr = getc(stream);
        while (isdigit(chr)) {
            input.modifiers *= 10;
            input.modifiers += (modifiers_t)(chr - '0');
            chr = getc(stream);
        }
    }
    switch (chr) {
        case '~':
        case 'u': {
            // easy, just use <number>
            break;
        }
        case 'A': {
            input.functional_key = KEY_UP;
            break;
        }
        case 'B': {
            input.functional_key = KEY_DOWN;
            break;
        }
        case 'C': {
            input.functional_key = KEY_RIGHT;
            break;
        }
        case 'D': {
            input.functional_key = KEY_LEFT;
            break;
        }
        case 'E': {
            input.functional_key = KEY_KP_BEGIN;
            break;
        }
        case 'F': {
            input.functional_key = KEY_END;
            break;
        }
        case 'H': {
            input.functional_key = KEY_HOME;
            break;
        }
        case 'P': {
            input.functional_key = KEY_F1;
            break;
        }
        case 'Q': {
            input.functional_key = KEY_F2;
            break;
        }
        case 'S': {
            input.functional_key = KEY_F4;
            break;
        }
        default: {
            PANIC("");
        }
    }
    return input;
}

input_t read_input(FILE* stream) {
    int chr = getc(stream);
    switch (chr) {
        // CSI escape
        case 0x1b: {
            // skip the [
            UNUSED(getc(stream));
            return read_kitty_key(stream);
        }
        case 0x7f:
        case 0x08: {
            return (input_t){
                .is_utf8        = false,
                .functional_key = KEY_BACKSPACE,
            };
        }
        case 0x09: {
            return (input_t){.is_utf8 = false, .functional_key = KEY_TAB};
        }
        case 0x0d: {
            return (input_t){.is_utf8 = false, .functional_key = KEY_ENTER};
        }
    }
    // okay so it's utf8
    char32_t result = 0;
    int iters       = 0;
    if ((chr & 0b10000000) == 0) {
        result = chr & 0b01111111;
        iters  = 0;
    } else if ((chr & 0b11100000) == 0b11000000) {
        result = chr & 0b00011111;
        iters  = 1;
    } else if ((chr & 0b11110000) == 0b11100000) {
        result = chr & 0b00001111;
        iters  = 2;
    } else if ((chr & 0b11111000) == 0b11110000) {
        result = chr & 0b00000111;
        iters  = 3;
    } else {
        PANIC("bad read!");
    }
    for (; iters > 0; iters--) {
        result = result << 6;
        result |= getc(stream) & 0b00111111;
    }

    return (input_t){.is_utf8 = true, .utf8 = result};
}

size_t char_size_utf8(char chr) {
    size_t result = 1;
    while (chr & 0b10000000) {
        result += 1;
        chr = chr << 1;
    }
    return result;
}

void move_cursor_to(size_t xpos, size_t ypos) {
    printf(CSI "%zu;%zuH", ypos + 1, xpos + 1);
}

void render_as_root(component_t* component, screen_t* screen) {
    // clear the screen
    printf(CSI "2J");
    move_cursor_to(0, 0);
    // figure out how big to make things
    size_t width  = component->min_xsize(screen, component);
    size_t height = component->min_ysize(screen, component);
    if (width > screen->width || height > screen->height) {
        printf("too small!\n");
        return;
    }
    if (component->expandability_x(screen, component) != 0) {
        width = screen->width;
    }
    if (component->expandability_y(screen, component) != 0) {
        height = screen->height;
    }
    component->render(screen, component, 0, width, 0, height);
}

static struct termios old_termios;

void tui_init() {
    tcgetattr(0, &old_termios);
    struct termios new_termios = old_termios;
    // disable buffered input
    // disable echo
    // disable input preprocessing (so now we handle things like ctrl-v)
    new_termios.c_lflag &= ~(ICANON | ECHO | IEXTEN);
    // disable software control flow (we handle ctrl-s and ctrl-q)
    // disable turning carriage returns to newlines (we handle ctrl-j and
    // ctrl-m)
    new_termios.c_iflag &= ~(IXON | ICRNL);
    // disable output preprocessing (e.g. adding carriage returns to newlines)
    new_termios.c_oflag &= ~OPOST;
    // reads timeout instantly (if there's nothing to be read)
    new_termios.c_cc[VTIME] = 0;
    // minimum number of bytes we can read (less important than timeout)
    new_termios.c_cc[VMIN] = 1;
    tcsetattr(0, TCSAFLUSH, &new_termios);

    // disable buffering
    setbuf(stdout, nullptr);

    // hide cursor
    printf(CSI "?25l");
    // save cursor pos
    printf(CSI "s");
    // disable reporting focus
    printf(CSI "?1004l");
    // save screen
    printf(CSI "?47h");
    // enter alt buff
    printf(CSI "?1049h");
    // kitty input
    printf(CSI ">1u");
    move_cursor_to(0, 0);
}
void tui_deinit() {
    // kitty uninput
    printf(CSI "<u");
    // exit alt buff
    printf(CSI "?1049h");
    // restore cursor pos
    printf(CSI "u");
    // restore screen
    printf(CSI "?47l");
    // show cursor
    printf(CSI "25h");

    tcsetattr(0, TCSANOW, &old_termios);
}

void write_sizes(screen_t* output) {
    struct winsize wsz;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &wsz);

    output->width  = wsz.ws_col;
    output->height = wsz.ws_row;
}
