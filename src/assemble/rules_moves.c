#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/parser_helpers.h"

static rule_result_t movk_family(
    parsed_element_t* pet,
    token_t* token,
    rs_imm_opt_shift_t* payload
) {
    switch (token->type) {
        case MOVK:
        case MOVN:
        case MOVZ: {
            break;
        }
        default: {
            return RULE_FAILED;
        }
    }

    pet->kind                 = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode   = token->type;
    pet->instruction.location = token->loc;
    pet->instruction.movk_family_instruction.opcode  = token->type;
    pet->instruction.movk_family_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(movk_family, 2, token_t, rs_imm_opt_shift_t)

static rule_result_t
mov(parsed_element_t* pet, token_t* token, reg_reg_opt_shift_t* payload) {
    if ((token->type != MOV && token->type != MVN) ||
        (token->type == MOV && (int)payload->has_shift)) {
        return RULE_FAILED;
    }

    pet->kind                                     = PARSED_ELEMENT_INSTRUCTION;
    pet->instruction.opcode                       = token->type;
    pet->instruction.location                     = token->loc;
    pet->instruction.mov_movn_instruction.opcode  = token->type;
    pet->instruction.mov_movn_instruction.payload = *payload;

    return RULE_MATCHED;
}

RULEIFY(mov, 2, token_t, reg_reg_opt_shift_t)

void add_move_rules(parser_t* parser) {
    add_rule(parser, movk_family_rule);
    add_rule(parser, mov_rule);
}
