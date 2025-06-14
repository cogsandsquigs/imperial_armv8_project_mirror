#include "assemble/parser_helpers.h"
#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "assemble/tokens.h"
#include "common/errors.h"
#include "common/stack.h"
#include <stdarg.h>
#include <stdlib.h>

static void free_parsed_elem_no_content(parsed_element_t* elem) {
    if ((int)elem->kind < TOKEN_TYPE_MAX) {
        // tis a token
        free(elem->token.value);
    } else {
        switch (elem->kind) {

            case PARSED_IDENTIFIER: {
                free(elem->identifier.name);
                break;
            }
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
    if ((token_type_t)elem->kind != COMMA) {
        return nullptr;
    }

    return &(elem->token.loc);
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

parsed_element_t* coerce_to_parsed_element_t(parsed_element_t* elem) {
    return elem;
}

rule_result_t ruleify(
    rule_result_t (*func)(parsed_element_t*, ...),
    parser_stack_t* stack,
    int n,
    ...
) {
    va_list args;
    va_start(args, n);
    void* result[16] = {nullptr}; // NOLINT
    if (n > 16) {                 // NOLINT
        PANIC("too big n!");
    }
    if (n > (int)stack->len) {
        va_end(args);
        return RULE_FAILED;
    }
    for (int i = 0; i < n; i++) {
        parsed_element_t* stack_pull =
            (parsed_element_t*)stack_get_at(stack, n - i - 1);
        if (!stack_pull) {
            va_end(args);
            return RULE_FAILED;
        }
        void* (*convert)(parsed_element_t*) =
            va_arg(args, void* (*)(parsed_element_t*));

        result[i] = convert(stack_pull);
        if (!result[i]) {
            va_end(args);
            return RULE_FAILED;
        }
    }
    va_end(args);
    parsed_element_t* pet = (parsed_element_t*)malloc(sizeof(parsed_element_t));
    // no nice way to unpack from array to variadic function, so we just do this
    if (func(
            pet, result[0], result[1], result[2], result[3], result[4],
            result[5], result[6], result[7], result[8], result[9], // NOLINT
            result[10], result[11], result[12], result[13],        // NOLINT
            result[14], result[15]                                 // NOLINT
        ) == RULE_FAILED) {
        free(pet);
        return RULE_FAILED;
    }
    for (int i = 0; i < n; i++) {
        free_parsed_elem_no_content((parsed_element_t*)stack_pop(stack));
    }
    stack_push(stack, pet);
    return RULE_MATCHED;
}
