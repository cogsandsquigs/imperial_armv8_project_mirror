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

static parsed_signed_immediate_t* coerce_to_parsed_signed_immediate_t (
    parsed_element_t* elem
) {
    if (elem->kind != PARSED_PAYLOAD_simm) {return nullptr;}
    return &(elem->simm);
}

static rule_result_t simm(
    parsed_element_t* pet,
    parsed_signed_immediate_t* simm,
    parsed_newline_t* _newline
) {
    UNUSED(_newline);
    pet->kind = PARSED_PAYLOAD_simm;
    pet->payload.simm.simm = *simm;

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
