#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include "assemble/rules_arith_logic.h"
#include "assemble/rules_branch.h"
#include "assemble/rules_load_store.h"
#include "assemble/rules_special.h"
#include "assemble/tokens.h"
#include "common/errors.h"
#include "common/stack.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// helper function to see if patterns match
// matches in the reverse! order as the stack pops!!
// so if you think we just parsed an identifier then a number, you should call
// does_stack_match(.., 2, PARSED_IDENTIFIER, PARSED_IMMEDIATE)
static bool does_stack_match(parser_stack_t* stack, size_t nkinds, ...) {
    va_list args;
    if (nkinds > stack->len) {
        return false;
    }
    va_start(args, nkinds);
    for (size_t i = 0; i < nkinds; i++) {
        parsed_element_kind_t kind = va_arg(args, parsed_element_kind_t);
        parsed_element_t* element =
            (parsed_element_t*)stack_get_at(stack, nkinds - i - 1);
        if (element->kind != kind) {
            va_end(args);
            return false;
        }
    }
    va_end(args);
    return true;
}

static void free_parsed_elem(parsed_element_t* elem) {
    if ((int)elem->kind < TOKEN_TYPE_MAX) {
        // tis a token
        free(elem->token.value);
    } else {
        switch (elem->kind) {

            case PARSED_IDENTIFIER: {
                free(elem->identifier.name);
                break;
            }
            case PARSED_LINE:
            case PARSED_FILE: {
                PANIC("you shouldn't be free_parsed_elem'ing this");
            }
            default: {
                break;
            }
        }
    }
    free(elem);
}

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

// convert some tokens to higher forms
static rule_result_t token_promoter(parsed_element_t* element, token_t* token) {
    switch (token->type) {
        case IDENTIFIER: {
            element->kind                = PARSED_IDENTIFIER;
            element->identifier.location = token->loc;
            element->identifier.name     = strdup(token->value);
            break;
        }
        case REGISTER: {
            element->kind         = PARSED_REGISTER;
            element->reg.location = token->loc;
            element->reg.is_64bit =
                (bool)(*(token->value) == 'x' || *(token->value) == 'X');
            element->reg.reg_idx = (int)strtol(token->value + 1, nullptr, 0);
            break;
        }
        case IMMEDIATE: {
            element->kind          = PARSED_IMMEDIATE;
            element->imm.location  = token->loc;
            element->imm.is_signed = *(token->value) == '-';
            if (element->imm.is_signed) {
                element->imm.signed_val = strtol(token->value, nullptr, 0);
            } else {
                element->imm.unsigned_val = strtoul(token->value, nullptr, 0);
            }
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
            pet->line->instruction = pet->instruction;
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
    parsed_identifier_t* id,
    parsed_immediate_t* imm
) {
    char* shift_name   = id->name;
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
    pet->shift.distance = imm->is_signed ? imm->signed_val : imm->unsigned_val;
    pet->shift.location = id->location;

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

    //  add_rule(parser, rs_rs_imm_with_shift_rule);
    // NOTE: ^ Now in `rules_arith_logic.h`

    add_arith_logic_rules_to_parser(parser);
    add_load_store_rules(parser);
    add_special_rules(parser);
    add_branch_rules(parser);
}
