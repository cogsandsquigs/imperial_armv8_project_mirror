#ifndef ASM_HELPERS_H
#define ASM_HELPERS_H

#include "assemble/errors.h"
#include "assemble/lexing.h"

/// Get the next character from the lexer.
char next_char(lexer_t* lexer);

/// Get the next character's position in the lexer. Does not advance the lexer.
///
/// WARN: This should be called before `next_char` to get the position of the
/// character returned by `next_char`!
location_t peek_location(lexer_t* lexer);

/// Peek the current character from the lexer without consuming it.
char peek_char(lexer_t* lexer);

/// Peek the next character from the lexer without consuming it or the current
/// char.
char peek_next_char(lexer_t* lexer);

/// Skips whitespace characters in the lexer. If you call `next_char` or
/// `peek_char` after this, it will return the next non-whitespace character or
/// EOF if there aren't any.
int skip_whitespace(lexer_t* lexer, lex_error_t* error);

int skip_whitespace_not_new_line(lexer_t* lexer, lex_error_t* error);

/// Expect a literal token, and return its value.
int expect_literal(token_t* ret, lexer_t* lexer, lex_error_t* error);

/// Expect a label token, and return its value.
int expect_label(token_t* ret, lexer_t* lexer, lex_error_t* error);

/// Expect a mnemonic token, and return its value.
int expect_mnemonic(token_t* ret, lexer_t* lexer, lex_error_t* error);

/// Expect a comma token, and return its value.
int expect_comma(token_t* ret, lexer_t* lexer, lex_error_t* error);

/// Expect a newline token, and return its value.
int expect_newline(token_t* ret, lexer_t* lexer, lex_error_t* error);

/// Expect a comment token, and return its value.
int expect_comment(token_t* ret, lexer_t* lexer, lex_error_t* error);

#endif // !ASM_HELPERS_H
