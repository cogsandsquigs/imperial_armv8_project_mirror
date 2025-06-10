#ifndef TOKENS_H
#define TOKENS_H

#include "assemble/location.h"

/// The type of a token.
typedef enum token_type {
    /**********
     * VALUES *
     **********/

    IMMEDIATE,
    RAWINT,
    REGISTER,
    IDENTIFIER,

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
    COLON,
    NEWLINE,
    TOK_EOF,
    TOKEN_TYPE_MAX,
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
bool token_streq(const token_t* token, const char* str);

#endif // !TOKENS_H
