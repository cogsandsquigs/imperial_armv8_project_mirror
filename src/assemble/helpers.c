#include <stdio.h>

#include "assemble/errors.h"
#include "assemble/helpers.h"
#include "common/errors.h"
#include <stdlib.h>

// NOLINTBEGIN

char next_char(lexer_t* lexer) {
    if (lexer->file == NULL) {
        return EOF; // No file to read from
    }

    char ch = (char)fgetc(lexer->file);

    if (ch == EOF) {
        return EOF; // End of file reached
    }

    // Update the lexer state

    lexer->next_char_idx++;

    if (ch == '\n') {
        lexer->next_char_line_idx++;
        lexer->next_char_column_idx = 0;
    } else {
        lexer->next_char_column_idx++;
    }

    return ch;
}

location_t peek_location(lexer_t* lexer) {
    location_t loc = {
        .line   = lexer->next_char_line_idx,
        .column = lexer->next_char_column_idx,
        .start  = lexer->next_char_idx,
        .end    = lexer->next_char_idx + 1, // End is exclusive, so we add 1
    };

    // If the next character is EOF, we don't want to increment the end
    if (peek_char(lexer) == EOF) {
        loc.end--; // Adjust end to not include EOF
    }

    return loc;
}

char peek_char(lexer_t* lexer) {
    if (lexer->file == NULL) {
        return EOF; // No file to read from
    }

    int ch = fgetc(lexer->file);
    int _  = ungetc(ch, lexer->file); // TODO: Handle EOF/errors?

    return (char)ch;
}

char peek_next_char(lexer_t* lexer) {
    if (lexer->file == NULL) {
        return EOF; // No file to read from
    }
    int current_ch = fgetc(lexer->file);
    int next_ch = fgetc(lexer->file);
    ungetc(next_ch, lexer->file);
    ungetc(current_ch, lexer->file);
    return (char)next_ch;
}

int skip_whitespace(lexer_t* lexer, lex_error_t* error) {
    char ch = peek_char(lexer);

    while (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        next_char(lexer);      // Consume the whitespace character
        ch = peek_char(lexer); // Peek the next character
    }

    return 0; // Return the next non-whitespace character or EOF
}

int skip_whitespace_not_new_line(lexer_t* lexer, lex_error_t* error) {
    char ch = peek_char(lexer);

    while (ch == ' ' || ch == '\t' || ch == '\r') {
        next_char(lexer);      // Consume the whitespace character
        ch = peek_char(lexer); // Peek the next character
    }

    return 0; // Return the next non-whitespace character or EOF
}

int expect_literal(token_t* ret, lexer_t* lexer, lex_error_t* error) {
    CREATE_ERROR(((lex_error_t){.location = peek_location(lexer)}));
}

// NOLINTEND
