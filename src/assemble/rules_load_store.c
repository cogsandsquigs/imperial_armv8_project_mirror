#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include <stdarg.h>

// ########## coercers ##########

static parsed_literal_t* coerce_to_parsed_literal_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_LITERAL) {
        return nullptr;
    }
    return &(elem->literal);
}

static parsed_bracket_open_t*
coerce_to_parsed_bracket_open_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_BRACKET_OPEN) {
        return nullptr;
    }
    return &(elem->bracket_open);
}

static parsed_bracket_open_t*
coerce_to_parsed_bracket_close_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_BRACKET_CLOSE) {
        return nullptr;
    }
    return &(elem->bracket_close);
}

static parsed_hashtag_t* coerce_to_parsed_hashtag_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_HASHTAG) {
        return nullptr;
    }
    return &(elem->hashtag);
}

static parsed_hashtag_t*
coerce_to_parsed_exclamation_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_EXCLAMATION) {
        return nullptr;
    }
    return &(elem->exclamation);
}

static parsed_payload_signed_immediate_t*
coerce_to_parsed_signed_immediate_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_SIGNED_IMMEDIATE) {
        return nullptr;
    }

    return &(elem->simm);
}

static reg_xs_simm_preindex_t*
coerce_to_reg_xs_simm_preindex_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_xs_simm_preindex) {
        return nullptr;
    }
    return &(elem->payload.addr_reg_xs_simm_preindex);
}

static reg_xs_simm_postindex_t*
coerce_to_reg_xs_simm_postindex_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_xs_simm_postindex) {
        return nullptr;
    }

    return &(elem->payload.addr_reg_xs_simm_postindex);
}

static reg_xs_opt_offset_t*
coerce_to_reg_xs_opt_offset_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_xs_opt_shift_unsigned_offset) {
        return nullptr;
    }

    return &(elem->payload.addr_reg_xs_opt_offset);
}

static reg_xs_xreg_t* coerce_to_reg_xs_xreg_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_xs_xm_register_offset) {
        return nullptr;
    }

    return &(elem->payload.addr_reg_xs_xreg);
}

static reg_literal_t* coerce_to_reg_literal_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_literal_ldr) {
        return nullptr;
    }
    return &(elem->payload.addr_reg_literal);
}

// ########## rule defs ##########

static rule_result_t reg_xs_simm_postindex(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* reg_xs,
    parsed_bracket_close_t* _closebr,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_payload_signed_immediate_t* simm,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_closebr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm_postindex;
    pet->payload.addr_reg_xs_simm_postindex.rt   = *reg_t;
    pet->payload.addr_reg_xs_simm_postindex.xs   = *reg_xs;
    pet->payload.addr_reg_xs_simm_postindex.simm = *simm;

    return RULE_MATCHED;
}

RULEIFY(
    reg_xs_simm_postindex,
    9,
    parsed_register_t,
    parsed_comma_t,
    parsed_bracket_open_t,
    parsed_register_t,
    parsed_bracket_close_t,
    parsed_comma_t,
    parsed_hashtag_t,
    parsed_signed_immediate_t,
    parsed_newline_t
)

static rule_result_t reg_xs_simm_preindex(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* reg_xs,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_payload_signed_immediate_t* simm,
    parsed_bracket_close_t* _closebr,
    parsed_exclamation_t* _exclamation,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_closebr);
    UNUSED(_exclamation);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm_preindex;
    pet->payload.addr_reg_xs_simm_preindex.rt   = *reg_t;
    pet->payload.addr_reg_xs_simm_preindex.xs   = *reg_xs;
    pet->payload.addr_reg_xs_simm_preindex.simm = *simm;

    return RULE_MATCHED;
}

RULEIFY(
    reg_xs_simm_preindex,
    10,
    parsed_register_t,
    parsed_comma_t,
    parsed_bracket_open_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_hashtag_t,
    parsed_signed_immediate_t,
    parsed_bracket_close_t,
    parsed_exclamation_t,
    parsed_newline_t
)

static rule_result_t reg_xs_with_offset(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* reg_xs,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_immediate_t* imm,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_opt_shift_unsigned_offset;
    pet->payload.addr_reg_xs_opt_offset.rt         = *reg_t;
    pet->payload.addr_reg_xs_opt_offset.xs         = *reg_xs;
    pet->payload.addr_reg_xs_opt_offset.has_offset = true;
    pet->payload.addr_reg_xs_opt_offset.imm        = *imm;

    return RULE_MATCHED;
}

RULEIFY(
    reg_xs_with_offset,
    9,
    parsed_register_t,
    parsed_comma_t,
    parsed_bracket_open_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_hashtag_t,
    parsed_signed_immediate_t,
    parsed_bracket_close_t,
    parsed_newline_t
)

static rule_result_t reg_xs(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* reg_xs,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    UNUSED(_comma);
    UNUSED(_openbr);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_opt_shift_unsigned_offset;
    pet->payload.addr_reg_xs_opt_offset.rt         = *reg_t;
    pet->payload.addr_reg_xs_opt_offset.xs         = *reg_xs;
    pet->payload.addr_reg_xs_opt_offset.has_offset = false;

    return RULE_MATCHED;
}

RULEIFY(
    reg_xs,
    6,
    parsed_register_t,
    parsed_comma_t,
    parsed_bracket_open_t,
    parsed_register_t,
    parsed_bracket_close_t,
    parsed_newline_t
)

static rule_result_t reg_xs_xreg(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* reg_xs,
    parsed_comma_t* _comma2,
    parsed_register_t* reg_xm,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind                        = PARSED_PAYLOAD_reg_xs_xm_register_offset;
    pet->payload.addr_reg_xs_xreg.rt = *reg_t;
    pet->payload.addr_reg_xs_xreg.xs = *reg_xs;
    pet->payload.addr_reg_xs_xreg.xm = *reg_xm;

    return RULE_MATCHED;
}

RULEIFY(
    reg_xs_xreg,
    8,
    parsed_register_t,
    parsed_comma_t,
    parsed_bracket_open_t,
    parsed_register_t,
    parsed_comma_t,
    parsed_register_t,
    parsed_bracket_close_t,
    parsed_newline_t
)

static rule_result_t reg_literal(
    parsed_element_t* pet,
    parsed_register_t* reg_t,
    parsed_comma_t* _comma,
    parsed_literal_t* literal,
    parsed_newline_t* _newline
) {
    UNUSED(_comma);
    UNUSED(_newline);
    pet->kind                             = PARSED_PAYLOAD_reg_literal_ldr;
    pet->payload.addr_reg_literal.rt      = *reg_t;
    pet->payload.addr_reg_literal.literal = *literal;

    return RULE_MATCHED;
}

RULEIFY(
    reg_literal,
    4,
    parsed_register_t,
    parsed_comma_t,
    parsed_literal_t,
    parsed_newline_t
)

static rule_result_t str_ldr_postindex(
    parsed_element_t* pet,
    token_t* token,
    reg_xs_simm_postindex_t* payload
) {
    if ((token->type != STR) && (token->type != LDR)) {
        return RULE_FAILED;
    }

    pet->kind                                   = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                   = token->loc;
    pet->instruction.opcode                     = token->type;
    pet->instruction.str_ldr_instruction.opcode = token->type;
    pet->instruction.str_ldr_instruction.kind   = POSTINDEX;
    pet->instruction.str_ldr_instruction.postindex_form = *payload;

    return RULE_MATCHED;
}

RULEIFY(str_ldr_postindex, 2, token_t, reg_xs_simm_postindex_t)

static rule_result_t str_ldr_preindex(
    parsed_element_t* pet,
    token_t* token,
    reg_xs_simm_preindex_t* payload
) {
    if ((token->type != STR) && (token->type != LDR)) {
        return RULE_FAILED;
    }

    pet->kind                                   = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                   = token->loc;
    pet->instruction.opcode                     = token->type;
    pet->instruction.str_ldr_instruction.opcode = token->type;
    pet->instruction.str_ldr_instruction.kind   = PREINDEX;
    pet->instruction.str_ldr_instruction.preindex_form = *payload;

    return RULE_MATCHED;
}

RULEIFY(str_ldr_preindex, 2, token_t, reg_xs_simm_preindex_t)

static rule_result_t str_ldr_unsigned_offset(
    parsed_element_t* pet,
    token_t* token,
    reg_xs_opt_offset_t* payload
) {
    if ((token->type != STR) && (token->type != LDR)) {
        return RULE_FAILED;
    }

    pet->kind                                   = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                   = token->loc;
    pet->instruction.opcode                     = token->type;
    pet->instruction.str_ldr_instruction.opcode = token->type;
    pet->instruction.str_ldr_instruction.kind   = REG_WITH_UNSIGNED_OFFSET;
    pet->instruction.str_ldr_instruction.unsigned_offset_form = *payload;

    return RULE_MATCHED;
}

RULEIFY(str_ldr_unsigned_offset, 2, token_t, reg_xs_opt_offset_t)

static rule_result_t str_ldr_reg_offset(
    parsed_element_t* pet,
    token_t* token,
    reg_xs_xreg_t* payload
) {
    if ((token->type != STR) && (token->type != LDR)) {
        return RULE_FAILED;
    }

    pet->kind                                     = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                     = token->loc;
    pet->instruction.opcode                       = token->type;
    pet->instruction.str_ldr_instruction.opcode   = token->type;
    pet->instruction.str_ldr_instruction.kind     = REG_OFFSET;
    pet->instruction.str_ldr_instruction.reg_form = *payload;

    return RULE_MATCHED;
}

RULEIFY(str_ldr_reg_offset, 2, token_t, reg_xs_xreg_t)

static rule_result_t
ldr_literal(parsed_element_t* pet, token_t* token, reg_literal_t* payload) {
    if (token->type != LDR) {
        return RULE_FAILED;
    }

    pet->kind                                   = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.location                   = token->loc;
    pet->instruction.opcode                     = token->type;
    pet->instruction.str_ldr_instruction.opcode = token->type;
    pet->instruction.str_ldr_instruction.kind   = REG_OFFSET;
    pet->instruction.str_ldr_instruction.literal_form = *payload;

    return RULE_MATCHED;
}

RULEIFY(ldr_literal, 2, token_t, reg_literal_t)

// Adding rules
void add_load_store_rules(parser_t* parser) {
    add_rule(parser, reg_xs_simm_postindex_rule);
    add_rule(parser, reg_xs_simm_preindex_rule);
    add_rule(parser, reg_xs_with_offset_rule);
    add_rule(parser, reg_xs_rule);
    add_rule(parser, reg_xs_xreg_rule);

    add_rule(parser, ldr_literal_rule);
    add_rule(parser, str_ldr_postindex_rule);
    add_rule(parser, str_ldr_preindex_rule);
    add_rule(parser, str_ldr_reg_offset_rule);
    add_rule(parser, str_ldr_unsigned_offset_rule);
}
