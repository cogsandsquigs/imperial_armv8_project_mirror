#ifndef TOKENS_H
#define TOKENS_H

#include <stdint.h>

/// The location of a token in the source code.
typedef struct location {
    /// The starting index of the token's first character, inclusive.
    uint32_t start;

    /// The endinndex of the token, exclusive. So if the token has an end
    /// character at `n`, then this will be `n + 1`.
    uint32_t end;

    /// Column number of the token's first character in the source code.
    uint32_t column;

    /// The line number of the token's first character in the source code.
    uint32_t line;
} location_t;

/// The type of a token.
typedef enum token_type {
    /**********
     * VALUES *
     **********/

    LITERAL,
    REGISTER,
    LABEL,

    /*************
     * MNEMONICS *
     *************/

    ADD,
    ADDS,
    SUB,
    SUBS,
    CMP,
    CMN,
    NEG,
    NEGS,
    AND,
    ANDS,
    BIC,
    BICS,
    EOR,
    EON,
    ORR,
    ORN,
    TST,
    MVN,
    MOV,
    MOVN,
    MOVK,
    MOVZ,
    MADD,
    MSUB,
    MUL,
    MNEG,
    B,
    BR,
    BEQ,
    BNE,
    BGE,
    BLT,
    BGT,
    BLE,
    BAL,

    /*********
     * MISC. *
     *********/

    COMMA,
    COMMENT,
    NEWLINE,
    WHITESPACE,
} token_type_t;

/// A token.
typedef struct token {
    /// The location of the token in the source code.
    location_t loc;

    /// The type of the token.
    token_type_t type;

    /// The string value of the token.
    char* value;
} token_t;

/// Checks if a given token is equal to a given string.
bool token_streq(const token_type_t* token, const char* str);

#endif // !TOKENS_H
