#include "assemble/helpers.h"
#include <stdio.h>

// NOLINTBEGIN(*-identifier-length)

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
        lexer->line_idx++;
        lexer->column_idx = 0;
    } else {
        lexer->column_idx++;
    }

    return ch;
}

char peek_char(lexer_t* lexer) {
    if (lexer->file == NULL) {
        return EOF; // No file to read from
    }

    int ch = fgetc(lexer->file);
    int _  = ungetc(ch, lexer->file); // TODO: Handle EOF/errors?

    return (char)ch;
}

char skip_whitespace(lexer_t* lexer) {
    char ch = peek_char(lexer);

    while (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        next_char(lexer);      // Consume the whitespace character
        ch = peek_char(lexer); // Peek the next character
    }

    return ch; // Return the next non-whitespace character or EOF
}

// NOLINTEND
