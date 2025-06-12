#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include <stdarg.h>

// ########## coercers ##########

static parsed_signed_immediate_t* coerce_to_parsed_signed_immediate_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_PAYLOAD_signed_immediate_t) {return nullptr;}
    return &(elem->simm);
}

// ########## rule defs ##########

static rule_result_t simm(
    parsed_element_t* pet,
    parsed_signed_immediate_t* simm,
    parsed_newline_t* _newline
) {
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_signed_immediate_t;
    pet->payload.simm = *simm;

    return RULE_MATCHED;
}

RULEIFY(
    simm,
    2,
    parsed_immediate_t,
    parsed_newline_t
)

// Adding rules
void add_special_rules(parser_t* parser) {
    add_rule(parser, simm_rule);
}
