#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include <stdarg.h>

// ########## coercers ##########

static parsed_literal_t* coerce_to_parsed_literal_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_PAYLOAD_literal_t) {return nullptr;}
    return &(elem->literal);
}

static parsed_register_t* coerce_to_parsed_xn_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_PAYLOAD_xn_t || !elem->reg.is_64bit) {return nullptr;}
    return &(elem->reg);
}

// ########## rule defs ##########

static rule_result_t literal(
    parsed_element_t* pet,
    parsed_literal_t* literal,
    parsed_newline_t* _newline
) {
    if (pet->token.type != BR) {return RULE_FAILED;}
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_literal_t;
    pet->payload.literal = *literal;

    return RULE_MATCHED;
}

RULEIFY(
    literal,
    2,
    parsed_literal_t,
    parsed_newline_t
)

static rule_result_t xn(
    parsed_element_t* pet,
    parsed_register_t* xn,
    parsed_newline_t* _newline
) {
    if (pet->token.type != B 
        && pet->token.type != BEQ 
        && pet->token.type != BNE 
        && pet->token.type != BGE 
        && pet->token.type != BLT 
        && pet->token.type != BGT 
        && pet->token.type != BLE 
        && pet->token.type != BAL) {return RULE_FAILED;}
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_xn_t;
    pet->payload.reg = *xn;

    return RULE_MATCHED;
}

RULEIFY(
    xn,
    2,
    parsed_register_t,
    parsed_newline_t
)

// Adding rules
void add_branch_rules(parser_t* parser) {
    add_rule(parser, literal_rule);
    add_rule(parser, xn_rule);
}
