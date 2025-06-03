#ifndef ASM_HELPERS_H
#define ASM_HELPERS_H

#include "assemble/lexing.h"

/// Get the next character from the lexer.
char next_char(lexer_t* lexer);

/// Peek the next character from the lexer without consuming it.
char peek_char(lexer_t* lexer);

/// Skips whitespace characters in the lexer. If you call `next_char` or
/// `peek_char` after this, it will return the next non-whitespace character or
/// EOF if there aren't any.
///
/// Returns the next non-whitespace character or EOF if there aren't any.
char skip_whitespace(lexer_t* lexer);

#endif // !ASM_HELPERS_H
