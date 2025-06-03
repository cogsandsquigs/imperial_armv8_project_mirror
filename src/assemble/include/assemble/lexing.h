#ifndef LEXING_H
#define LEXING_H

#include <stdint.h>
#include <stdio.h>

#include "assemble/tokens.h"

typedef struct lexer {
    /// Handler for a file
    FILE* file;

    /// Index of the next character to read from the file.
    uint32_t next_char_idx;

    /// Index of the line we are currently on.
    uint32_t line_idx;

    /// Index of the column we are currently on.
    uint32_t column_idx;
} lexer_t;

/// Initializes a lexer.
lexer_t new_lexer(FILE* file);

/// Gets the next token from the lexer.
token_t next_token(lexer_t* lexer);

#endif // !LEXING_H
