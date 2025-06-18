#include "assemble/parser_helpers.h"
#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/tokens.h"
#include "common/errors.h"
#include "common/stack.h"
#include <stdarg.h>
#include <stdlib.h>

void free_parsed_elem_no_content(parsed_element_t* elem) {
    if ((int)elem->kind < TOKEN_TYPE_MAX) {
        // tis a token
        free(elem->token.value);
    } else {
        switch (elem->kind) {
                /*
                            case PARSED_IDENTIFIER: {
                                free(elem->identifier.name);
                                break;
                            } */
            default: {
                break;
            }
        }
    }
    free(elem);
}

parsed_register_t* coerce_to_parsed_register_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_REGISTER) {
        return nullptr;
    }
    return &(elem->reg);
}
parsed_file_t* coerce_to_parsed_file_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_FILE) {
        return nullptr;
    }
    return elem->file;
}
parsed_line_t* coerce_to_parsed_line_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_LINE) {
        return nullptr;
    }
    return elem->line;
}

token_t* coerce_to_token_t(parsed_element_t* elem) {
    if ((int)elem->kind >= TOKEN_TYPE_MAX) {
        return nullptr;
    }
    return &(elem->token);
}

parsed_identifier_t* coerce_to_parsed_identifier_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_IDENTIFIER) {
        return nullptr;
    }

    return &(elem->identifier);
}

parsed_immediate_t* coerce_to_parsed_immediate_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_IMMEDIATE) {
        return nullptr;
    }

    return &(elem->imm);
}

parsed_comma_t* coerce_to_parsed_comma_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_COMMA) {
        return nullptr;
    }

    return &(elem->token.loc);
}

parsed_element_t* coerce_to_parsed_element_t(parsed_element_t* elem) {
    return elem;
}
parsed_newline_t* coerce_to_parsed_newline_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_NEWLINE) {
        return nullptr;
    }

    return &(elem->newline);
}
parsed_shift_t* coerce_to_parsed_shift_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_SHIFT) {
        return nullptr;
    }

    return &(elem->shift);
}

rs_rs_imm_opt_shift_t* coerce_to_rs_rs_imm_opt_shift_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_rs_rs_imm_opt_shift) {
        return nullptr;
    }

    return &(elem->payload.rs_rs_imm_opt_shift);
}

reg_reg_reg_opt_shift_t*
coerce_to_reg_reg_reg_opt_shift_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_reg_reg_opt_shift) {
        return nullptr;
    }

    return &(elem->payload.reg_reg_reg_opt_shift);
}

reg_reg_reg_reg_t* coerce_to_reg_reg_reg_reg_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_reg_reg_reg) {
        return nullptr;
    }

    return &(elem->payload.reg_reg_reg_reg);
}

rs_imm_opt_shift_t* coerce_to_rs_imm_opt_shift_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_rs_imm_opt_shift) {
        return nullptr;
    }

    return &(elem->payload.rs_imm_opt_shift);
}

reg_reg_opt_shift_t* coerce_to_reg_reg_opt_shift_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_PAYLOAD_reg_reg_opt_shift) {
        return nullptr;
    }

    return &(elem->payload.reg_reg_opt_shift);
}
