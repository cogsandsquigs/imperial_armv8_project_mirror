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
    if (elem->kind != PARSED_REGISTER) {return nullptr;}
    return &(elem->reg);
}
parsed_file_t* coerce_to_parsed_file_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_FILE) {return nullptr;}
    return elem->file;
}
parsed_line_t* coerce_to_parsed_line_t(parsed_element_t* elem) {
    if (elem->kind != PARSED_LINE) {return nullptr;}
    return elem->line;
}

token_t* coerce_to_token_t(parsed_element_t* elem) {
    if ((int)elem->kind >= TOKEN_TYPE_MAX) {return nullptr;}
    return &(elem->token);
}

rule_result_t ruleify(
    rule_result_t (*func)(parsed_element_t*, ...),
    parser_stack_t* stack,
    int n,
    ...
) {
    va_list args;
    va_start(args, n);
    void* result[16];
    if (n > 16) {
        PANIC("too big n!");
    }
    for (int i = 0; i < n; i++) {
        parsed_element_t* stack_pull =
            (parsed_element_t*)stack_get_at(stack, n - i - 1);
        if (!stack_pull) {
            return RULE_FAILED;
        }
        void* (*convert)(parsed_element_t*) =
            va_arg(args, void* (*)(parsed_element_t*));
        result[i] = convert(stack_pull);
        if (!result[i]) {
            return RULE_FAILED;
        }
    }
    parsed_element_t* pet = (parsed_element_t*)malloc(sizeof(parsed_element_t));
    // no nice way to unpack from array to variadic function, so we just do this
    if (func(
            pet, result[0], result[1], result[2], result[3], result[4],
            result[5], result[6], result[7], result[8], result[9], result[10],
            result[11], result[12], result[13], result[14], result[15]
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
