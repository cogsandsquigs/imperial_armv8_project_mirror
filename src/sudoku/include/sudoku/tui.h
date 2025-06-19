#ifndef SUDOKU_TUI_H
#define SUDOKU_TUI_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

typedef uint_least32_t char32_t;

typedef struct screen {
    size_t width;
    size_t height;
} screen_t;

#define CSI "\x1b["

// designed around kitty's input
// generated from
// https://sw.kovidgoyal.net/kitty/keyboard-protocol/#functional-key-definitions
typedef enum input_key {
    KEY_ESCAPE = 27,
    // also 0x0d
    KEY_ENTER = 13,
    // also 0x09
    KEY_TAB = 9,
    // also 0x7f or 0x08
    KEY_BACKSPACE = 127,
    // 2~
    KEY_INSERT = 2,
    // 3~
    KEY_DELETE = 3,
    // 1D
    KEY_LEFT = 130,
    // 1C
    KEY_RIGHT = 131,
    // 1A
    KEY_UP = 132,
    // 1B
    KEY_DOWN = 133,
    // 5~
    KEY_PGUP = 5,
    // 6~
    KEY_PGDOWN = 6,
    // 1H or 7~
    KEY_HOME = 7,
    // 1F or 8~
    KEY_END = 8,
    // 1P or 11~
    KEY_F1 = 11,
    // 1Q or 12~
    KEY_F2 = 12,
    // 13~
    KEY_F3 = 13,
    // 1S or 14~
    KEY_F4 = 14,
    // 15~
    KEY_F5 = 15,
    // 17~
    KEY_F6 = 17,
    // 18~
    KEY_F7 = 18,
    // 19~
    KEY_F8 = 19,
    // 20~
    KEY_F9 = 20,
    // 21~
    KEY_F10 = 21,
    // 23~
    KEY_F11 = 23,
    // 24~
    KEY_F12 = 24,
    // 1E or 57427~
    KEY_KP_BEGIN             = 57427,
    KEY_CAPS_LOCK            = 57358,
    KEY_SCROLL_LOCK          = 57359,
    KEY_NUM_LOCK             = 57360,
    KEY_PRINT_SCREEN         = 57361,
    KEY_PAUSE                = 57362,
    KEY_MENU                 = 57363,
    KEY_F13                  = 57376,
    KEY_F14                  = 57377,
    KEY_F15                  = 57378,
    KEY_F16                  = 57379,
    KEY_F17                  = 57380,
    KEY_F18                  = 57381,
    KEY_F19                  = 57382,
    KEY_F20                  = 57383,
    KEY_F21                  = 57384,
    KEY_F22                  = 57385,
    KEY_F23                  = 57386,
    KEY_F24                  = 57387,
    KEY_F25                  = 57388,
    KEY_F26                  = 57389,
    KEY_F27                  = 57390,
    KEY_F28                  = 57391,
    KEY_F29                  = 57392,
    KEY_F30                  = 57393,
    KEY_F31                  = 57394,
    KEY_F32                  = 57395,
    KEY_F33                  = 57396,
    KEY_F34                  = 57397,
    KEY_F35                  = 57398,
    KEY_KP_0                 = 57399,
    KEY_KP_1                 = 57400,
    KEY_KP_2                 = 57401,
    KEY_KP_3                 = 57402,
    KEY_KP_4                 = 57403,
    KEY_KP_5                 = 57404,
    KEY_KP_6                 = 57405,
    KEY_KP_7                 = 57406,
    KEY_KP_8                 = 57407,
    KEY_KP_9                 = 57408,
    KEY_KP_DECIMAL           = 57409,
    KEY_KP_DIVIDE            = 57410,
    KEY_KP_MULTIPLY          = 57411,
    KEY_KP_SUBTRACT          = 57412,
    KEY_KP_ADD               = 57413,
    KEY_KP_ENTER             = 57414,
    KEY_KP_EQUAL             = 57415,
    KEY_KP_SEPARATOR         = 57416,
    KEY_KP_LEFT              = 57417,
    KEY_KP_RIGHT             = 57418,
    KEY_KP_UP                = 57419,
    KEY_KP_DOWN              = 57420,
    KEY_KP_PAGE_UP           = 57421,
    KEY_KP_PAGE_DOWN         = 57422,
    KEY_KP_HOME              = 57423,
    KEY_KP_END               = 57424,
    KEY_KP_INSERT            = 57425,
    KEY_KP_DELETE            = 57426,
    KEY_MEDIA_PLAY           = 57428,
    KEY_MEDIA_PAUSE          = 57429,
    KEY_MEDIA_PLAY_PAUSE     = 57430,
    KEY_MEDIA_REVERSE        = 57431,
    KEY_MEDIA_STOP           = 57432,
    KEY_MEDIA_FAST_FORWARD   = 57433,
    KEY_MEDIA_REWIND         = 57434,
    KEY_MEDIA_TRACK_NEXT     = 57435,
    KEY_MEDIA_TRACK_PREVIOUS = 57436,
    KEY_MEDIA_RECORD         = 57437,
    KEY_LOWER_VOLUME         = 57438,
    KEY_RAISE_VOLUME         = 57439,
    KEY_MUTE_VOLUME          = 57440,
    KEY_LEFT_SHIFT           = 57441,
    KEY_LEFT_CONTROL         = 57442,
    KEY_LEFT_ALT             = 57443,
    KEY_LEFT_SUPER           = 57444,
    KEY_LEFT_HYPER           = 57445,
    KEY_LEFT_META            = 57446,
    KEY_RIGHT_SHIFT          = 57447,
    KEY_RIGHT_CONTROL        = 57448,
    KEY_RIGHT_ALT            = 57449,
    KEY_RIGHT_SUPER          = 57450,
    KEY_RIGHT_HYPER          = 57451,
    KEY_RIGHT_META           = 57452,
    KEY_ISO_LEVEL3_SHIFT     = 57453,
    KEY_ISO_LEVEL5_SHIFT     = 57454,

} input_key_t;

typedef enum modifiers {
    MOD_SHIFT     = 0b1,
    MOD_ALT       = 0b10,
    MOD_CTRL      = 0b100,
    MOD_SUPER     = 0b1000,
    MOD_HYPER     = 0b10000,
    MOD_META      = 0b100000,
    MOD_CAPS_LOCK = 0b1000000,
    MOD_NUM_LOCK  = 0b10000000,
} modifiers_t;

typedef struct input {
    bool is_utf8;
    union {
        char32_t utf8;
        struct {
            input_key_t functional_key;
            modifiers_t modifiers;
        };
    };
} input_t;

void move_cursor_to(size_t xpos, size_t ypos);

// 1, 2, 3 or 4
size_t char_size_utf8(char chr);

input_t read_input(FILE* stream);

void tui_init();
void tui_deinit();

void write_sizes(screen_t* output);

#endif // !SUDOKU_TUI_H
