#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include "assemble/tokens.h"
#include "common/errors.h"
#include "common/stack.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static rule_result_t reg_reg_reg_reg(
    parsed_element_t* pet,
    parsed_register_t* reg_d,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma2,
    parsed_register_t* reg_m,
    parsed_comma_t* _comma3,
    parsed_register_t* reg_a,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_comma3);
    UNUSED(_newline);
    pet->kind                       = PARSED_PAYLOAD_reg_reg_reg_reg;
    pet->payload.reg_reg_reg_reg.rd = *reg_d;
    pet->payload.reg_reg_reg_reg.rn = *reg_n;
    pet->payload.reg_reg_reg_reg.rm = *reg_m;
    pet->payload.reg_reg_reg_reg.ra = *reg_a;

    return RULE_MATCHED;
}

RULEIFY(
    reg_reg_reg_reg,
    8,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_newline_t
)

/**
 * Rule to parse add, adds, sub, subs, assuming register or stack pointer.
 */
static rule_result_t rs_rs_imm_with_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_d,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma2,
    parsed_immediate_t* imm,
    parsed_comma_t* _comma3,
    parsed_shift_t* shift,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_comma3);
    UNUSED(_newline);
    pet->kind                            = PARSED_PAYLOAD_rs_rs_imm_opt_shift;
    pet->payload.rs_rs_imm_opt_shift.imm = *imm;
    pet->payload.rs_rs_imm_opt_shift.has_shift = true;
    pet->payload.rs_rs_imm_opt_shift.shift     = *shift;
    pet->payload.rs_rs_imm_opt_shift.rn        = *reg_n;
    pet->payload.rs_rs_imm_opt_shift.rd        = *reg_d;

    return RULE_MATCHED;
}

RULEIFY(
    rs_rs_imm_with_shift,
    8,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_immediate_t,
    parsed_comma_t,
    parsed_shift_t,
    parsed_newline_t
)

static rule_result_t rs_rs_imm_no_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_d,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma2,
    parsed_immediate_t* imm,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_newline);
    pet->kind                            = PARSED_PAYLOAD_rs_rs_imm_opt_shift;
    pet->payload.rs_rs_imm_opt_shift.imm = *imm;
    pet->payload.rs_rs_imm_opt_shift.has_shift = false;
    pet->payload.rs_rs_imm_opt_shift.rn        = *reg_n;
    pet->payload.rs_rs_imm_opt_shift.rd        = *reg_d;

    return RULE_MATCHED;
}

RULEIFY(
    rs_rs_imm_no_shift,
    6,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_immediate_t,
    parsed_newline_t
)

static rule_result_t rs_imm_with_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma1,
    parsed_immediate_t* imm,
    parsed_comma_t* _comma2,
    parsed_shift_t* shift,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_newline);
    pet->kind                               = PARSED_PAYLOAD_rs_imm_opt_shift;
    pet->payload.rs_imm_opt_shift.imm       = *imm;
    pet->payload.rs_imm_opt_shift.has_shift = true;
    pet->payload.rs_imm_opt_shift.shift     = *shift;
    pet->payload.rs_imm_opt_shift.rn        = *reg_n;

    return RULE_MATCHED;
}

RULEIFY(
    rs_imm_with_shift,
    6,
    parsed_register_t,
    parsed_comma_t,
    parsed_immediate_t,
    parsed_comma_t,
    parsed_shift_t,
    parsed_newline_t
)

static rule_result_t rs_imm_no_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma1,
    parsed_immediate_t* imm,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_newline);
    pet->kind                               = PARSED_PAYLOAD_rs_imm_opt_shift;
    pet->payload.rs_imm_opt_shift.imm       = *imm;
    pet->payload.rs_imm_opt_shift.has_shift = false;
    pet->payload.rs_imm_opt_shift.rn        = *reg_n;

    return RULE_MATCHED;
}

RULEIFY(
    rs_imm_no_shift,
    4,
    parsed_register_t,
    parsed_comma_t,
    parsed_immediate_t,
    parsed_newline_t
)

static rule_result_t reg_reg_reg_with_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_d,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma2,
    parsed_register_t* reg_m,
    parsed_comma_t* _comma3,
    parsed_shift_t* shift,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_comma3);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_reg_reg_opt_shift;
    pet->payload.reg_reg_reg_opt_shift.has_shift = true;
    pet->payload.reg_reg_reg_opt_shift.shift     = *shift;
    pet->payload.reg_reg_reg_opt_shift.rn        = *reg_n;
    pet->payload.reg_reg_reg_opt_shift.rd        = *reg_d;
    pet->payload.reg_reg_reg_opt_shift.rm        = *reg_m;

    return RULE_MATCHED;
}

RULEIFY(
    reg_reg_reg_with_shift,
    8,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_shift_t,
    parsed_newline_t
)

static rule_result_t reg_reg_reg_no_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_d,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma2,
    parsed_register_t* reg_m,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_reg_reg_opt_shift;
    pet->payload.reg_reg_reg_opt_shift.has_shift = false;
    pet->payload.reg_reg_reg_opt_shift.rn        = *reg_n;
    pet->payload.reg_reg_reg_opt_shift.rd        = *reg_d;
    pet->payload.reg_reg_reg_opt_shift.rm        = *reg_m;

    return RULE_MATCHED;
}

RULEIFY(
    reg_reg_reg_no_shift,
    6,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_newline_t
)

static rule_result_t reg_reg_with_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_m,
    parsed_comma_t* _comma2,
    parsed_shift_t* shift,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_newline);
    pet->kind                                = PARSED_PAYLOAD_reg_reg_opt_shift;
    pet->payload.reg_reg_opt_shift.has_shift = true;
    pet->payload.reg_reg_opt_shift.shift     = *shift;
    pet->payload.reg_reg_opt_shift.rn        = *reg_n;
    pet->payload.reg_reg_opt_shift.rm        = *reg_m;

    return RULE_MATCHED;
}

RULEIFY(
    reg_reg_with_shift,
    6,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_shift_t,
    parsed_newline_t
)

static rule_result_t reg_reg_no_shift(
    parsed_element_t* pet,
    parsed_register_t* reg_n,
    parsed_comma_t* _comma1,
    parsed_register_t* reg_m,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_newline);
    pet->kind                                = PARSED_PAYLOAD_reg_reg_opt_shift;
    pet->payload.reg_reg_opt_shift.has_shift = false;
    pet->payload.reg_reg_opt_shift.rn        = *reg_n;
    pet->payload.reg_reg_opt_shift.rm        = *reg_m;

    return RULE_MATCHED;
}

rule_result_t reg_reg_no_shift_rule_func(parser_stack_t* stack) {
    void* args[4] = {nullptr};
    parsed_element_t* stack_pull;
    int idx     = 0;
    int local_n = 4;
    stack_pull  = (parsed_element_t*)stack_get_at(stack, local_n - idx - 1);
    if (stack_pull == nullptr) {
        return RULE_FAILED;
    }
    args[idx] = coerce_to_parsed_register_t(stack_pull);
    if (args[idx] == nullptr) {
        return RULE_FAILED;
    }
    idx++;
    ;
    stack_pull = (parsed_element_t*)stack_get_at(stack, local_n - idx - 1);
    if (stack_pull == nullptr) {
        return RULE_FAILED;
    }
    args[idx] = coerce_to_parsed_comma_t(stack_pull);
    if (args[idx] == nullptr) {
        return RULE_FAILED;
    }
    idx++;
    ;
    stack_pull = (parsed_element_t*)stack_get_at(stack, local_n - idx - 1);
    if (stack_pull == nullptr) {
        return RULE_FAILED;
    }
    args[idx] = coerce_to_parsed_register_t(stack_pull);
    if (args[idx] == nullptr) {
        return RULE_FAILED;
    }
    idx++;
    ;
    stack_pull = (parsed_element_t*)stack_get_at(stack, local_n - idx - 1);
    if (stack_pull == nullptr) {
        return RULE_FAILED;
    }
    args[idx] = coerce_to_parsed_newline_t(stack_pull);
    if (args[idx] == nullptr) {
        return RULE_FAILED;
    }
    idx++;
    ;
    parsed_element_t* pet = (parsed_element_t*)malloc(sizeof(parsed_element_t));
    idx                   = 0;
    rule_result_t result  = reg_reg_no_shift(
        pet, (args[idx++]), (args[idx++]), (args[idx++]), (args[idx++])
    );
    if (result == RULE_FAILED) {
        free(pet);
        return RULE_FAILED;
    }
    for (int i = 0; i < 4; i++) {
        free_parsed_elem_no_content(stack_pop(stack));
    }
    stack_push(stack, pet);
    return RULE_MATCHED;
}
const parser_rule_entry_t reg_reg_no_shift_rule = {
    .length = 4,
    .func   = reg_reg_no_shift_rule_func
};

static rule_result_t add_family_imm(
    parsed_element_t* pet,
    token_t* token,
    rs_rs_imm_opt_shift_t* payload
) {
    switch (token->type) {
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
    pet->kind                                      = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                      = token->loc;
    pet->instruction.opcode                        = token->type;
    pet->instruction.add_family_instruction.opcode = token->type;
    pet->instruction.add_family_instruction.is_immediate_form = true;
    pet->instruction.add_family_instruction.imm_form          = *payload;

    return RULE_MATCHED;
}

RULEIFY(add_family_imm, 2, token_t, rs_rs_imm_opt_shift_t)

static rule_result_t add_family_reg(
    parsed_element_t* pet,
    token_t* token,
    reg_reg_reg_opt_shift_t* payload
) {
    switch (token->type) {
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
    pet->kind                                      = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                      = token->loc;
    pet->instruction.opcode                        = token->type;
    pet->instruction.add_family_instruction.opcode = token->type;
    pet->instruction.add_family_instruction.is_immediate_form = false;
    pet->instruction.add_family_instruction.reg_form          = *payload;

    return RULE_MATCHED;
}

RULEIFY(add_family_reg, 2, token_t, reg_reg_reg_opt_shift_t)

static rule_result_t cmp_neg_family_imm(
    parsed_element_t* pet,
    token_t* token,
    rs_imm_opt_shift_t* payload
) {
    switch (token->type) {
        case NEG:
        case NEGS:
        case CMN:
        case CMP: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    pet->kind                 = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location = token->loc;
    pet->instruction.opcode   = token->type;
    pet->instruction.cmp_neg_family_instruction.opcode            = token->type;
    pet->instruction.cmp_neg_family_instruction.is_immediate_form = true;
    pet->instruction.cmp_neg_family_instruction.imm_form          = *payload;

    return RULE_MATCHED;
}

RULEIFY(cmp_neg_family_imm, 2, token_t, rs_imm_opt_shift_t)

static rule_result_t cmp_neg_family_reg(
    parsed_element_t* pet,
    token_t* token,
    reg_reg_opt_shift_t* payload
) {
    switch (token->type) {
        case CMP:
        case CMN:
        case NEGS:
        case NEG: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    pet->kind                 = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location = token->loc;
    pet->instruction.opcode   = token->type;
    pet->instruction.cmp_neg_family_instruction.opcode            = token->type;
    pet->instruction.cmp_neg_family_instruction.is_immediate_form = false;
    pet->instruction.cmp_neg_family_instruction.reg_form          = *payload;

    return RULE_MATCHED;
}

RULEIFY(cmp_neg_family_reg, 2, token_t, reg_reg_opt_shift_t)

static rule_result_t tst_family(
    parsed_element_t* pet,
    token_t* token,
    reg_reg_opt_shift_t* payload
) {
    if (token->type != TST) {
        return RULE_FAILED;
    }

    pet->kind                 = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location = token->loc;
    pet->instruction.opcode   = token->type;
    pet->instruction.tst_family_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(tst_family, 2, token_t, reg_reg_opt_shift_t)

static rule_result_t
madd_msub(parsed_element_t* pet, token_t* token, reg_reg_reg_reg_t* payload) {
    if (token->type != MADD && token->type != MSUB) {
        return RULE_FAILED;
    }
    pet->kind                                      = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode                        = token->type;
    pet->instruction.location                      = token->loc;
    pet->instruction.madd_msub_instruction.opcode  = token->type;
    pet->instruction.madd_msub_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(madd_msub, 2, token_t, reg_reg_reg_reg_t)

static rule_result_t mul_mneg(
    parsed_element_t* pet,
    token_t* token,
    reg_reg_reg_opt_shift_t* payload
) {
    if ((token->type != MUL && token->type != MNEG) ||
        (int)payload->has_shift) {
        return RULE_FAILED;
    }

    pet->kind                                     = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode                       = token->type;
    pet->instruction.location                     = token->loc;
    pet->instruction.mul_mneg_instruction.opcode  = token->type;
    pet->instruction.mul_mneg_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(mul_mneg, 2, token_t, reg_reg_reg_opt_shift_t)

static rule_result_t and_family(
    parsed_element_t* pet,
    token_t* token,
    reg_reg_reg_opt_shift_t* payload
) {
    switch (token->type) {
        case AND:
        case ANDS:
        case BIC:
        case BICS:
        case EOR:
        case ORR:
        case EON:
        case ORN: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    pet->kind                                      = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                      = token->loc;
    pet->instruction.opcode                        = token->type;
    pet->instruction.and_family_instruction.opcode = token->type;
    pet->instruction.and_family_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(and_family, 2, token_t, reg_reg_reg_opt_shift_t)

void add_arith_logic_rules_to_parser(parser_t* parser) {
    add_rule(parser, rs_rs_imm_with_shift_rule);
    add_rule(parser, rs_rs_imm_no_shift_rule);
    add_rule(parser, rs_imm_with_shift_rule);
    add_rule(parser, rs_imm_no_shift_rule);
    add_rule(parser, and_family_rule);
    add_rule(parser, reg_reg_reg_reg_rule);
    add_rule(parser, reg_reg_reg_with_shift_rule);
    add_rule(parser, reg_reg_reg_no_shift_rule);
    add_rule(parser, reg_reg_with_shift_rule);
    add_rule(parser, reg_reg_no_shift_rule);
    add_rule(parser, add_family_reg_rule);
    add_rule(parser, add_family_imm_rule);
    add_rule(parser, cmp_neg_family_reg_rule);
    add_rule(parser, cmp_neg_family_imm_rule);
    add_rule(parser, tst_family_rule);
    add_rule(parser, madd_msub_rule);
    add_rule(parser, mul_mneg_rule);
}
