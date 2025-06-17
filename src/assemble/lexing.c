#include "assemble/lexing.h"
#include "assemble/errors.h"
#include "assemble/helpers.h"
#include "assemble/tokens.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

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

    skip_whitespace_not_new_line(lexer, error);
    location_t location = peek_location(lexer);
    char ch             = peek_char(lexer);
    switch (ch) {
        case EOF: {
            token->loc   = location;
            token->type  = TOK_EOF;
            token->value = NULL;
            return 0;
        }
        case ',': {
            next_char(lexer);
            token->loc   = location;
            token->type  = COMMA;
            token->value = strdup(",");
            return 0;
        }
        case '.': {
            next_char(lexer);
            token->loc   = location;
            token->type  = DOT;
            token->value = strdup(".");
            return 0;
        }
        case ':': {
            next_char(lexer);
            token->loc   = location;
            token->type  = COLON;
            token->value = strdup(":");
            return 0;
        }
        case '\n': {
            next_char(lexer);
            token->loc   = location;
            token->type  = NEWLINE;
            token->value = strdup("\n");
            return 0;
        }
        case '[': {
            next_char(lexer);
            token->loc   = location;
            token->type  = BRACKET_OPEN;
            token->value = strdup("[");
            return 0;
        }
        case ']': {
            next_char(lexer);
            token->loc   = location;
            token->type  = BRACKET_CLOSE;
            token->value = strdup("]");
            return 0;
        }
        case '#': {
            next_char(lexer);
            token->loc   = location;
            token->type  = HASHTAG;
            token->value = strdup("#");
            return 0;
        }
        case '<': {
            next_char(lexer);
            token->loc   = location;
            token->type  = ANGLE_OPEN;
            token->value = strdup("<");
            return 0;
        }
        case '>': {
            next_char(lexer);
            token->loc   = location;
            token->type  = ANGLE_CLOSE;
            token->value = strdup(">");
            return 0;
        }
        case '|': {
            next_char(lexer);
            token->loc   = location;
            token->type  = BAR;
            token->value = strdup("|");
            return 0;
        }
        case '!': {
            next_char(lexer);
            token->loc   = location;
            token->type  = EXCLAMATION;
            token->value = strdup("!");
            return 0;
        }
        case '{': {
            next_char(lexer);
            token->loc   = location;
            token->type  = CURLY_OPEN;
            token->value = strdup("{");
            return 0;
        }
        case '}': {
            next_char(lexer);
            token->loc   = location;
            token->type  = CURLY_CLOSE;
            token->value = strdup("}");
            return 0;
        }
    }
    char phrase[128];
    int i = 0;
    if (ch == '0' && peek_next_char(lexer) == 'x') {
        phrase[i++] = '0';
        phrase[i++] = 'x';
        next_char(lexer);
        next_char(lexer);
        ch = peek_char(lexer);
        while (isxdigit(ch)) {
            phrase[i++] = ch;
            next_char(lexer);
            ch = peek_char(lexer);
        }
        phrase[i]      = '\0';
        token->loc     = location;
        token->loc.end = lexer->next_char_idx;
        token->type    = RAWINT;
        token->value   = strdup(phrase);
        return 0;
    }
    if (isdigit(ch) || ch == '-') {
        if (ch == '-') {
            phrase[i++] = ch;
            next_char(lexer);
            ch = peek_char(lexer);
        }
        while (isdigit(ch)) {
            phrase[i++] = ch;
            next_char(lexer);
            ch = peek_char(lexer);
        }
        phrase[i]      = '\0';
        token->loc     = location;
        token->loc.end = lexer->next_char_idx;
        token->type    = RAWINT;
        token->value   = strdup(phrase);
        return 0;
    } else if (isalpha(ch) || ch == '_') {
        while (isalnum(ch) || ch == '_' || ch == '.') {
            phrase[i++] = ch;
            next_char(lexer);
            ch = peek_char(lexer);
        }
        phrase[i]         = '\0';
        token_type_t type = IDENTIFIER;
        struct {
            const char* name;
            token_type_t type;
        } keywords[] = {
            {"add", ADD},   {"adds", ADDS},    {"sub", SUB},   {"subs", SUBS},
            {"cmp", CMP},   {"cmn", CMN},      {"neg", NEG},   {"negs", NEGS},
            {"and", AND},   {"ands", ANDS},    {"bic", BIC},   {"bics", BICS},
            {"str", STR},   {"ldr", LDR},      {"eor", EOR},   {"eon", EON},
            {"orr", ORR},   {"orn", ORN},      {"tst", TST},   {"mvn", MVN},
            {"mov", MOV},   {"movn", MOVN},    {"movk", MOVK}, {"movz", MOVZ},
            {"madd", MADD}, {"msub", MSUB},    {"mul", MUL},   {"mneg", MNEG},
            {"b", B},       {"br", BR},        {"b.eq", BEQ},  {"b.ne", BNE},
            {"b.ge", BGE},  {"b.lt", BLT},     {"b.gt", BGT},  {"b.le", BLE},
            {"b.al", BAL},  {NULL, IDENTIFIER}
        };
        for (int j = 0; keywords[j].name != NULL; j++) {
            if (strcmp(phrase, keywords[j].name) == 0) {
                type = keywords[j].type;
                break;
            }
        }
        token->loc     = location;
        token->loc.end = lexer->next_char_idx;
        token->type    = type;
        token->value   = strdup(phrase);
        return 0;
    }

    return -1;
}
