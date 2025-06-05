#include "assemble/errors.h"
#include "assemble/helpers.h"
#include "assemble/lexing.h"
#include "common/errors.h"

lexer_t new_lexer(FILE* file) {
    lexer_t lexer = {
        file,
        .next_char_idx        = 0,
        .next_char_line_idx   = 1,
        .next_char_column_idx = 1,
    };

    return lexer;
}

/// Gets the next token from the lexer.
int next_token(token_t* token, lexer_t* lexer, lex_error_t* error) {

    TRY(expect_literal, token, lexer);

    return 0;
}
