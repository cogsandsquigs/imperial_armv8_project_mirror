#ifndef LEXING_H
#define LEXING_H

#include <stdint.h>
#include <stdio.h>

#include "assemble/errors.h"
#include "assemble/tokens.h"

typedef struct lexer {
    /// Handler for a file
    FILE* file;

    /// Index of the next character to read from the file.
    uint32_t next_char_idx;

    /// Index of the line of the next character.
    uint32_t next_char_line_idx;

    /// Index of the column of the next character.
    uint32_t next_char_column_idx;
} lexer_t;

/// Initializes a lexer.
lexer_t new_lexer(FILE* file);

/// Gets the next token from the lexer.
int next_token(token_t* token, lexer_t* lexer, lex_error_t* error);

#endif // !LEXING_H
