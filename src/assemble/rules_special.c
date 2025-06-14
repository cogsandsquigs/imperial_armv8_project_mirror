#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include <stdarg.h>
#include <string.h>

// ########## coercers ##########

static parsed_payload_signed_immediate_t*
coerce_to_parsed_payload_signed_immediate_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_signed_immediate_t) {
        return nullptr;
    }
    return &(elem->simm);
}

static parsed_dot_t* coerce_to_parsed_dot_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_DOT) {
        return nullptr;
    }

    return &(elem->dot);
}

// ########## rule defs ##########

static rule_result_t simm(
    parsed_element_t* pet,
    parsed_payload_signed_immediate_t* simm,
    parsed_newline_t* _newline
) {
    UNUSED(_newline);
    pet->kind         = PARSED_PAYLOAD_signed_immediate_t;
    pet->payload.simm = *simm;

    return RULE_MATCHED;
}

RULEIFY(simm, 2, parsed_immediate_t, parsed_newline_t)

static rule_result_t int_directive(
    parsed_element_t* pet,
    parsed_dot_t* dot,
    parsed_identifier_t* name,
    parsed_payload_signed_immediate_t* payload
) {
    if (strcmp("int", name->name) != 0) {
        return RULE_FAILED;
    }

    pet->kind                               = PARSED_DIRECTIVE;
    pet->directive.directive                = DIR_INT;
    pet->directive.int_directive.is_signed  = true;
    pet->directive.int_directive.signed_val = payload->value;

    return RULE_MATCHED;
}

RULEIFY(
    int_directive,
    3,
    parsed_dot_t,
    parsed_identifier_t,
    parsed_payload_signed_immediate_t
)

// Adding rules
void add_special_rules(parser_t* parser) {
    add_rule(parser, simm_rule);
    add_rule(parser, int_directive_rule);
}
