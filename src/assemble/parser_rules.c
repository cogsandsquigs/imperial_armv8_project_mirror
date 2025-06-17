#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include "assemble/rules_arith_logic.h"
#include "assemble/rules_branch.h"
#include "assemble/rules_load_store.h"
#include "assemble/rules_move.h"
#include "assemble/rules_special.h"
#include "assemble/tokens.h"
#include "common/stack.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

// ****************
// *  BASE RULES  *
// ****************

// if we have a [file, element] combo, combine them
static rule_result_t
file_builder(parsed_element_t* pet, parsed_file_t* file, parsed_line_t* line) {
    parsed_file_element_t* pfe =
        (parsed_file_element_t*)malloc(sizeof(parsed_file_element_t));
    pfe->line = line;
    pfe->next = nullptr;
    pet->kind = PARSED_FILE;
    if (file->head == nullptr) {
        file->head = pfe;
        file->tail = pfe;
    } else {
        file->tail->next = pfe;
        file->tail       = pfe;
    }
    pet->file = file;

    return RULE_MATCHED;
}

RULEIFY(file_builder, 2, parsed_file_t, parsed_line_t)

// if we have a [file, newline] eat the extra newline
static rule_result_t
newline_eater(parsed_element_t* pet, parsed_file_t* file, token_t* tok) {
    if (tok->type != NEWLINE) {
        return RULE_FAILED;
    }
    pet->kind = PARSED_FILE;
    pet->file = file;
    return RULE_MATCHED;
}

RULEIFY(newline_eater, 2, parsed_file_t, token_t)

static rule_result_t
immediate(parsed_element_t* pet, token_t* hash, token_t* number) {
    // TODO: hexints
    if (hash->type != HASHTAG || number->type != RAWINT) {
        return RULE_FAILED;
    }

    pet->kind          = PARSED_IMMEDIATE;
    pet->imm.is_signed = *(number->value) == '-';
    if (pet->imm.is_signed) {
        pet->imm.signed_val = strtol(number->value, nullptr, 0);
    } else {
        pet->imm.unsigned_val = strtoul(number->value, nullptr, 0);
    }

    return RULE_MATCHED;
}

RULEIFY(immediate, 2, token_t, token_t)

static int parse_register(const char* input, bool* is_64bit, int* idx) {
    size_t len = strlen(input);
    if (len != 2 && len != 3) {
        return 1;
    }
    switch (*input) {
        case 'x': {
            *is_64bit = true;
            break;
        }
        case 'w': {
            *is_64bit = false;
            break;
        }
        default: {
            return 1;
        }
    }
    if (strcmp(input + 1, "zr") == 0) {
        *idx = -1;
        return 0;
    }
    if (isdigit(*(input + 1)) && (len == 2 || isdigit(*(input + 2)))) {
        *idx = (int)strtol(input + 1, nullptr, 10); // NOLINT
        return 0;
    }
    return 1;
}

// convert some tokens to higher forms
static rule_result_t token_promoter(parsed_element_t* element, token_t* token) {
    switch (token->type) {
        case IDENTIFIER: {
            // check to see if we actually have a register
            if (parse_register(
                    token->value, &(element->reg.is_64bit),
                    &(element->reg.reg_idx)
                ) == 0) {
                element->kind         = PARSED_REGISTER;
                element->reg.location = token->loc;
                break;
            }
            element->kind                = PARSED_IDENTIFIER;
            element->identifier.location = token->loc;
            element->identifier.name     = strdup(token->value);
            break;
        }
        case COMMA: {
            element->kind  = PARSED_COMMA;
            element->comma = token->loc;
            break;
        }
        case NEWLINE: {
            element->kind    = PARSED_NEWLINE;
            element->newline = token->loc;
            break;
        }
        case DOT: {
            element->kind = PARSED_DOT;
            element->dot  = token->loc;
            break;
        }
        case EXCLAMATION: {
            element->kind        = PARSED_EXCLAMATION;
            element->exclamation = token->loc;
            break;
        }
        case BRACKET_OPEN: {
            element->kind         = PARSED_BRACKET_OPEN;
            element->bracket_open = token->loc;
            break;
        }
        case BRACKET_CLOSE: {
            element->kind          = PARSED_BRACKET_CLOSE;
            element->bracket_close = token->loc;
            break;
        }

        default: {
            return RULE_FAILED;
        }
    }
    return RULE_MATCHED;
}

RULEIFY(token_promoter, 1, token_t)

// Take instructions, directives, and labels into lines
static rule_result_t
line_promoter(parsed_element_t* pet, parsed_element_t* elem) {
    pet->line = (parsed_line_t*)malloc(sizeof(parsed_line_t));
    pet->kind = PARSED_LINE;
    switch (elem->kind) {
        case PARSED_ELEMENT_INSTRUCTION: {
            pet->line->kind        = PARSED_INSTRUCTION;
            pet->line->instruction = elem->instruction;
            break;
        }
        case PARSED_ELEMENT_DIRECTIVE: {
            pet->line->kind      = PARSED_DIRECTIVE;
            pet->line->directive = elem->directive;
            break;
        }
        case PARSED_ELEMENT_LABEL: {
            pet->line->kind  = PARSED_LABEL;
            pet->line->label = elem->label;
            break;
        }
        default: {
            free(pet->line);
            return RULE_FAILED;
        }
    }
    return RULE_MATCHED;
}

RULEIFY(line_promoter, 1, parsed_element_t)

// Actual Rules
//
static rule_result_t shift_parser(
    parsed_element_t* pet,
    parsed_identifier_t* identifier,
    parsed_immediate_t* imm
) {
    char* shift_name   = identifier->name;
    shift_t shift_type = SHIFT_LSL;
    if (strcmp(shift_name, "lsl") == 0) {
        shift_type = SHIFT_LSL;
    } else if (strcmp(shift_name, "lsr") == 0) {
        shift_type = SHIFT_LSR;
    } else if (strcmp(shift_name, "asr") == 0) {
        shift_type = SHIFT_ASR;
    } else if (strcmp(shift_name, "ror") == 0) {
        shift_type = SHIFT_ROR;
    } else {
        return RULE_FAILED;
    }

    pet->kind             = PARSED_SHIFT;
    pet->shift.shift_type = shift_type;
    // TODO: bounds-check these
    pet->shift.distance =
        (int)imm->is_signed ? imm->signed_val : (int64_t)imm->unsigned_val;
    pet->shift.location = identifier->location;

    return RULE_MATCHED;
}

RULEIFY(shift_parser, 2, parsed_identifier_t, parsed_immediate_t)

// Adding rules
void add_rules_to_parser(parser_t* parser) {
    add_rule(parser, file_builder_rule);
    add_rule(parser, newline_eater_rule);
    add_rule(parser, token_promoter_rule);
    add_rule(parser, line_promoter_rule);
    add_rule(parser, shift_parser_rule);
    add_rule(parser, immediate_rule);

    //  add_rule(parser, rs_rs_imm_with_shift_rule);
    // NOTE: ^ Now in `rules_arith_logic.h`

    add_arith_logic_rules_to_parser(parser);
    add_load_store_rules(parser);
    add_special_rules(parser);
    add_move_rules(parser);
    add_branch_rules(parser);
}
