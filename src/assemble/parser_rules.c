#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/tokens.h"
#include "common/errors.h"
#include "common/stack.h"
#include <ctype.h>
#include <stdarg.h>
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
static rule_result_t file_builder_rule(parser_stack_t* stack) {
    if (stack->len != 2 ||
        !does_stack_match(stack, 2, PARSED_FILE, PARSED_LINE)) {
        return RULE_FAILED;
    }
    parsed_element_t* line_elem = stack_pop(stack);
    parsed_file_element_t* line_file_elem =
        (parsed_file_element_t*)malloc(sizeof(parsed_file_element_t));
    line_file_elem->line = line_elem->line;
    free(line_elem);
    line_file_elem->next        = nullptr;

    parsed_element_t* file_elem = (parsed_element_t*)stack_get_at(stack, 0);
    if (file_elem->file->head == nullptr) {
        file_elem->file->head = line_file_elem;
        file_elem->file->tail = line_file_elem;
    } else {
        file_elem->file->tail->next = line_file_elem;
        file_elem->file->tail       = line_file_elem;
    }

    return RULE_MATCHED;
}

// if we have a [file, newline] eat the extra newline
static rule_result_t newline_eater_rule(parser_stack_t* stack) {
    if (stack->len != 2 || !does_stack_match(stack, 2, PARSED_FILE, NEWLINE)) {
        return RULE_FAILED;
    }
    free(stack_pop(stack));
    return RULE_MATCHED;
}

// convert some tokens to higher forms
static rule_result_t token_promoter_rule(parser_stack_t* stack) {
    parsed_element_t* curr_elem = stack_get_at(stack, 0);
    if (curr_elem == nullptr) {
        return RULE_FAILED;
    }
    parsed_element_t* element =
        (parsed_element_t*)malloc(sizeof(parsed_element_t));
    switch ((token_type_t)curr_elem->kind) {
        case IDENTIFIER: {
            element->kind                = PARSED_IDENTIFIER;
            element->identifier.location = curr_elem->token.loc;
            element->identifier.name     = curr_elem->token.value;
            break;
        }
        case REGISTER: {
            element->kind         = PARSED_REGISTER;
            element->reg.location = curr_elem->token.loc;
            element->reg.is_64bit = (bool)(*(curr_elem->token.value) == 'x' ||
                                           *(curr_elem->token.value) == 'X');
            element->reg.reg_idx =
                (int)strtol(curr_elem->token.value + 1, nullptr, 0);
            break;
        }
        case IMMEDIATE: {
            element->kind          = PARSED_IMMEDIATE;
            element->imm.location  = curr_elem->token.loc;
            element->imm.is_signed = *(curr_elem->token.value) == '-';
            if (element->imm.is_signed) {
                element->imm.signed_val =
                    strtol(curr_elem->token.value, nullptr, 0);
            } else {
                element->imm.unsigned_val =
                    strtoul(curr_elem->token.value, nullptr, 0);
            }
            break;
        }
        default: {
            free(element);
            return RULE_FAILED;
        }
    }
    free(stack_pop(stack));
    stack_push(stack, element);
    return RULE_MATCHED;
}

// Actual Rules

static rule_result_t shift_parser_rule(parser_stack_t* stack) {
    if (!does_stack_match(stack, 2, PARSED_IDENTIFIER, PARSED_IMMEDIATE)) {
        return RULE_FAILED;
    }
    // don't pop immediately, just check that we're good
    char* shift_name =
        strdup(((parsed_element_t*)stack_get_at(stack, 1))->identifier.name);
    for (char* chr = shift_name; *chr != '\0'; chr++) {
        *chr = (char)tolower(*chr);
    }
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
        free(shift_name);
        return RULE_FAILED;
    }
    parsed_element_t* offset   = stack_pop(stack);
    parsed_element_t* shift_id = stack_pop(stack);
    parsed_element_t* shift_elem =
        (parsed_element_t*)malloc(sizeof(parsed_element_t));
    shift_elem->kind             = PARSED_SHIFT;
    shift_elem->shift.distance   = (int)offset->imm.is_signed
                                       ? (int)offset->imm.signed_val
                                       : (int)offset->imm.unsigned_val;
    shift_elem->shift.location   = shift_id->identifier.location;
    shift_elem->shift.shift_type = shift_type;

    // free stuff
    free(shift_name);
    free_parsed_elem(shift_id);
    free_parsed_elem(offset);

    // push backk to stack
    stack_push(stack, shift_elem);

    return RULE_MATCHED;
}

static rule_result_t rs_rs_imm_opt_shift_rule(parser_stack_t* stack) {
    bool has_shift          = false;
    parsed_element_t* shift = nullptr;
    if (does_stack_match(
            stack, 8, PARSED_REGISTER, COMMA, // NOLINT 8 is not a magic number
            PARSED_REGISTER, COMMA, PARSED_IMMEDIATE, COMMA, PARSED_SHIFT,
            NEWLINE
        )) {
        has_shift = true;
        // eat newline
        free_parsed_elem(stack_pop(stack));
        shift = stack_pop(stack);
        // eat comma
        free_parsed_elem(stack_pop(stack));
    } else if (does_stack_match(
                   stack, 6, PARSED_REGISTER, // NOLINT 6 is not a magic number
                   COMMA, PARSED_REGISTER, COMMA, PARSED_IMMEDIATE, NEWLINE
               )) { // eat newline
        free_parsed_elem(stack_pop(stack));
    } else {
        return RULE_FAILED;
    }

    parsed_element_t* imm = stack_pop(stack);
    free_parsed_elem(stack_pop(stack));
    parsed_element_t* regn = stack_pop(stack);
    free_parsed_elem(stack_pop(stack));
    parsed_element_t* regd = stack_pop(stack);

    parsed_element_t* result =
        (parsed_element_t*)malloc(sizeof(parsed_element_t));
    result->kind = PARSED_PAYLOAD_rs_rs_imm_opt_shift;
    result->payload.rs_rs_imm_opt_shift.has_shift = has_shift;
    if (has_shift) {
        result->payload.rs_rs_imm_opt_shift.shift = shift->shift;
    }
    result->payload.rs_rs_imm_opt_shift.rd  = regd->reg;
    result->payload.rs_rs_imm_opt_shift.rn  = regn->reg;
    result->payload.rs_rs_imm_opt_shift.imm = imm->imm;

    free_parsed_elem(imm);
    free_parsed_elem(regn);
    free_parsed_elem(regd);
    if (shift) {
        free_parsed_elem(shift);
    }

    stack_push(stack, result);
    return RULE_MATCHED;
}

static rule_result_t reg_reg_reg_opt_shift_rule(parser_stack_t* stack) {
    bool has_shift          = false;
    parsed_element_t* shift = nullptr;
    if (does_stack_match(
            stack, 8, PARSED_REGISTER, COMMA, // NOLINT 8 is not a magic number
            PARSED_REGISTER, COMMA, PARSED_REGISTER, COMMA, PARSED_SHIFT,
            NEWLINE
        )) {
        has_shift = true;
        // eat newline
        free_parsed_elem(stack_pop(stack));
        shift = stack_pop(stack);
        // eat comma
        free_parsed_elem(stack_pop(stack));
    } else if (does_stack_match(
                   stack, 6, PARSED_REGISTER, // NOLINT 6 is not a magic number
                   COMMA, PARSED_REGISTER, COMMA, PARSED_REGISTER, NEWLINE
               )) { // eat newline
        free_parsed_elem(stack_pop(stack));
    } else {
        return RULE_FAILED;
    }

    parsed_element_t* regm = stack_pop(stack);
    free_parsed_elem(stack_pop(stack));
    parsed_element_t* regn = stack_pop(stack);
    free_parsed_elem(stack_pop(stack));
    parsed_element_t* regd = stack_pop(stack);

    parsed_element_t* result =
        (parsed_element_t*)malloc(sizeof(parsed_element_t));
    result->kind = PARSED_PAYLOAD_reg_reg_reg_opt_shift;
    result->payload.reg_reg_reg_opt_shift.has_shift = has_shift;
    if (has_shift) {
        result->payload.reg_reg_reg_opt_shift.shift = shift->shift;
    }
    result->payload.reg_reg_reg_opt_shift.rd = regd->reg;
    result->payload.reg_reg_reg_opt_shift.rn = regn->reg;
    result->payload.reg_reg_reg_opt_shift.rm = regm->reg;

    free_parsed_elem(regm);
    free_parsed_elem(regn);
    free_parsed_elem(regd);
    if (shift) {
        free_parsed_elem(shift);
    }

    stack_push(stack, result);
    return RULE_MATCHED;
}

static rule_result_t add_family_instruction_rule(parser_stack_t* stack) {
    // we expect [..., <opcode>, <rs_rs_imm_opt_shift/reg_reg_reg_opt_shift>]
    parsed_element_t* opcode = (parsed_element_t*)stack_get_at(stack, 1);
    if (!opcode) {
        return RULE_FAILED;
    }
    switch ((token_type_t)opcode->kind) {
        case ADD:
        case ADDS:
        case SUB:
        case SUBS: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    parsed_element_t* payload = (parsed_element_t*)stack_get_at(stack, 0);
    parsed_add_family_instruction_t add_family_instruction;
    add_family_instruction.opcode = (token_type_t)opcode->kind;
    switch (payload->kind) {
        case PARSED_PAYLOAD_reg_reg_reg_opt_shift: {
            add_family_instruction.is_immediate_form = false;
            add_family_instruction.reg_form =
                payload->payload.reg_reg_reg_opt_shift;
            break;
        }
        case PARSED_PAYLOAD_rs_rs_imm_opt_shift: {
            add_family_instruction.is_immediate_form = true;
            add_family_instruction.imm_form =
                payload->payload.rs_rs_imm_opt_shift;
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    // now we know we match, take it off the stack
    stack_pop(stack);
    stack_pop(stack);

    parsed_instruction_t instruction = {
        .opcode                 = (token_type_t)opcode->kind,
        .location               = opcode->token.loc,
        .add_family_instruction = add_family_instruction
    };

    parsed_element_t* element =
        (parsed_element_t*)malloc(sizeof(parsed_element_t));
    element->kind              = PARSED_LINE;
    element->line              = (parsed_line_t*)malloc(sizeof(parsed_line_t));
    element->line->kind        = PARSED_INSTRUCTION;
    element->line->instruction = instruction;

    // free stuff
    free_parsed_elem(opcode);
    free_parsed_elem(payload);

    stack_push(stack, element);

    return RULE_MATCHED;
}

// Adding rules
void add_rules_to_parser(parser_t* parser) {
    add_rule(parser, file_builder_rule);
    add_rule(parser, newline_eater_rule);
    add_rule(parser, token_promoter_rule);
    add_rule(parser, shift_parser_rule);
    add_rule(parser, rs_rs_imm_opt_shift_rule);
    add_rule(parser, reg_reg_reg_opt_shift_rule);
    add_rule(parser, add_family_instruction_rule);
}
