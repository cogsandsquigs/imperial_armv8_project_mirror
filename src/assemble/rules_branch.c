#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"
#include "assemble/tokens.h"
#include <stdarg.h>
#include <string.h>

// ########## coercers ##########

static parsed_payload_identifier_t*
coerce_to_parsed_payload_identifier_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_identifier_t) {
        return nullptr;
    }
    return &(elem->payload.identifier);
}

static parsed_register_t*
coerce_to_parsed_payload_xn_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_xn_t || !elem->reg.is_64bit) {
        return nullptr;
    }
    return &(elem->reg);
}

// ########## rule defs ##########

static rule_result_t identifier(
    parsed_element_t* pet,
    parsed_identifier_t* identifier,
    parsed_newline_t* _newline
) {
    UNUSED(_newline);
    pet->kind                    = PARSED_PAYLOAD_identifier_t;
    pet->payload.identifier      = *identifier;
    pet->payload.identifier.name = strdup(identifier->name);

    return RULE_MATCHED;
}

RULEIFY(identifier, 2, parsed_identifier_t, parsed_newline_t)

static rule_result_t
xn(parsed_element_t* pet,
   parsed_register_t* reg_xn,
   parsed_newline_t* _newline) {
    UNUSED(_newline);
    pet->kind        = PARSED_PAYLOAD_xn_t;
    pet->payload.reg = *reg_xn;

    return RULE_MATCHED;
}

RULEIFY(xn, 2, parsed_register_t, parsed_newline_t)

static rule_result_t b_family(
    parsed_element_t* pet,
    token_t* token,
    parsed_payload_identifier_t* identifier
) {
    switch (token->type) {
        case B:
        case BEQ:
        case BNE:
        case BGE:
        case BLT:
        case BGT:
        case BLE:
        case BAL: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }
    pet->kind                                    = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode                      = token->type;
    pet->instruction.location                    = token->loc;
    pet->instruction.b_family_instruction.opcode = token->type;
    pet->instruction.b_family_instruction.identifier = *identifier;

    return RULE_MATCHED;
}

RULEIFY(b_family, 2, token_t, parsed_payload_identifier_t)

static rule_result_t
br_family(parsed_element_t* pet, token_t* token, parsed_payload_xn_t* reg_xn) {
    if (token->type != BR) {
        return RULE_FAILED;
    }
    pet->kind                           = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode             = token->type;
    pet->instruction.br_instruction.reg = *reg_xn;
    pet->instruction.location           = token->loc;

    return RULE_MATCHED;
}

RULEIFY(br_family, 2, token_t, parsed_payload_xn_t)

// Adding rules
void add_branch_rules(parser_t* parser) {
    add_rule(parser, identifier_rule);
    add_rule(parser, xn_rule);
    add_rule(parser, b_family_rule);
    add_rule(parser, br_family_rule);
}
