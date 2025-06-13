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

/**
 * Rule to parse add, adds, sub, subs, assuming register or stack pointer.
 */
static rule_result_t rs_rs_imm_with_shift(
    parsed_element_t* pet,
    parsed_register_t* rd,
    parsed_comma_t* _comma1,
    parsed_register_t* rn,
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
    pet->payload.rs_rs_imm_opt_shift.rn        = *rn;
    pet->payload.rs_rs_imm_opt_shift.rd        = *rd;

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

static rule_result_t reg_reg_reg_opt_shift(
    parsed_element_t* pet,
    parsed_register_t* rd,
    parsed_comma_t* _comma1,
    parsed_register_t* rn,
    parsed_comma_t* _comma2,
    parsed_register_t* rm,
    parsed_comma_t* _comma3,
    parsed_shift_t* shift,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_comma2);
    UNUSED(_comma3);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_reg_reg_opt_shift;
    pet->payload.rs_rs_imm_opt_shift.has_shift = true;
    pet->payload.rs_rs_imm_opt_shift.shift     = *shift;
    pet->payload.rs_rs_imm_opt_shift.rn        = *rn;
    pet->payload.rs_rs_imm_opt_shift.rd        = *rd;
    pet->payload.reg_reg_reg_opt_shift.rm      = *rm;

    return RULE_MATCHED;
}

RULEIFY(
    reg_reg_reg_opt_shift,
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

void add_arith_logic_rules_to_parser(parser_t* parser) {
    add_rule(parser, rs_rs_imm_with_shift_rule);
    add_rule(parser, reg_reg_reg_opt_shift_rule);
}
