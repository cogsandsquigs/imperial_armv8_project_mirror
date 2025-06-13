#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include <stdarg.h>

// ########## coercers ##########

static parsed_literal_t* coerce_to_parsed_literal_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_LITERAL) {return nullptr;}
    return &(elem->literal);
}

static parsed_bracket_open_t* coerce_to_parsed_bracket_open_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_BRACKET_OPEN) {return nullptr;}
    return &(elem->bracket_open);
}

static parsed_bracket_open_t* coerce_to_parsed_bracket_close_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_BRACKET_CLOSE) {return nullptr;}
    return &(elem->bracket_close);
}

static parsed_hashtag_t* coerce_to_parsed_hashtag_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_HASHTAG) {return nullptr;}
    return &(elem->hashtag);
}

static parsed_hashtag_t* coerce_to_parsed_exclamation_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_EXCLAMATION) {return nullptr;}
    return &(elem->exclamation);
}

static parsed_signed_immediate_t* coerce_to_parsed_signed_immediate_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_SIGNED_IMMEDIATE) {
        return nullptr;
    }

    return &(elem->simm);
}

// ########## rule defs ##########

static rule_result_t reg_xs_simm_postindex(
    parsed_element_t* pet,
    parsed_register_t* rt,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* xs,
    parsed_bracket_close_t* _closebr,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_signed_immediate_t* simm,
    parsed_newline_t* _newline
) {
    if (pet->token.type != STR && pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_closebr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_xs_simm.rt = *rt;
    pet->payload.reg_xs_simm.xs = *xs;
    pet->payload.reg_xs_simm.simm = *simm;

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
    parsed_register_t* rt,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* xs,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_signed_immediate_t* simm,
    parsed_bracket_close_t* _closebr,
    parsed_exclamation_t* _exclamation,
    parsed_newline_t* _newline
) {
    if (pet->token.type != STR && pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_closebr);
    UNUSED(_exclamation);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_xs_simm.rt = *rt;
    pet->payload.reg_xs_simm.xs = *xs;
    pet->payload.reg_xs_simm.simm = *simm;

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
    parsed_register_t* rt,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* xs,
    parsed_comma_t* _comma2,
    parsed_hashtag_t* _hashtag,
    parsed_immediate_t* imm,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    if (pet->token.type != STR && pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_hashtag);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_xs_opt_offset.rt = *rt;
    pet->payload.reg_xs_opt_offset.xs = *xs;
    pet->payload.reg_xs_opt_offset.has_offset = true;
    pet->payload.reg_xs_opt_offset.imm = *imm;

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
    parsed_register_t* rt,
    parsed_comma_t* _comma,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* xs,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    if (pet->token.type != STR && pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma);
    UNUSED(_openbr);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_xs_opt_offset.rt = *rt;
    pet->payload.reg_xs_opt_offset.xs = *xs;
    pet->payload.reg_xs_opt_offset.has_offset = false;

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
    parsed_register_t* rt,
    parsed_comma_t* _comma1,
    parsed_bracket_open_t* _openbr,
    parsed_register_t* xs,
    parsed_comma_t* _comma2,
    parsed_register_t* xm,
    parsed_bracket_close_t* _closebr,
    parsed_newline_t* _newline
) {
    if (pet->token.type != STR && pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma1);
    UNUSED(_openbr);
    UNUSED(_comma2);
    UNUSED(_closebr);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_xs_xreg.rt = *rt;
    pet->payload.reg_xs_xreg.xs = *xs;
    pet->payload.reg_xs_xreg.xm = *xm;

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
    parsed_register_t* rt,
    parsed_comma_t* _comma,
    parsed_literal_t* literal,
    parsed_newline_t* _newline
) {
    if (pet->token.type != LDR) {return RULE_FAILED;}
    UNUSED(_comma);
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_reg_xs_simm;
    pet->payload.reg_literal.rt = *rt;
    pet->payload.reg_literal.literal = *literal;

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

// Adding rules
void add_load_store_rules(parser_t* parser) {
    add_rule(parser, reg_xs_simm_postindex_rule);
    add_rule(parser, reg_xs_simm_preindex_rule);
    add_rule(parser, reg_xs_with_offset_rule);
    add_rule(parser, reg_xs_rule);
    add_rule(parser, reg_xs_xreg_rule);
}
