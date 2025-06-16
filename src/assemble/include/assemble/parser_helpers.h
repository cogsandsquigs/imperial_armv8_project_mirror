#ifndef PARSER_HELPERS_H
#define PARSER_HELPERS_H

#include <stdlib.h>

#include "common/utils.h"

#define TO_COERCE(x) M_CONCAT(coerce_to_, x)
#define WHACK(v)                                                               \
    stack_pull = (parsed_element_t*)stack_get_at(stack, local_n - idx - 1);    \
    if (stack_pull == nullptr) {                                               \
        return RULE_FAILED;                                                    \
    }                                                                          \
    args[idx] = TO_COERCE(v)(stack_pull);                                      \
    if (args[idx] == nullptr) {                                                \
        return RULE_FAILED;                                                    \
    }                                                                          \
    idx++;

#define PTR(v) v*
#define CALLIFY(v) (args[idx++])

// Given some function f(parsed_element_t*, alpha_t*, beta_t*, ...) (n alphas),
// that doesn't take ownership of any parameters
// build a function f_rule that is rule-compliant
// i.e. will match if we just parsed a beta, and before that an alpha
//
// Invoke this as RULEIFY(f, n, alpha_t, beta_t, ...)
#define RULEIFY(f, n, ...)                                                     \
    rule_result_t M_CONCAT(f, _rule_func)(parser_stack_t * stack) {            \
        void* args[n] = {nullptr};                                             \
        parsed_element_t* stack_pull;                                          \
        int idx     = 0;                                                       \
        int local_n = n;                                                       \
        MAP16_SEMI(WHACK, __VA_ARGS__);                                        \
        parsed_element_t* pet =                                                \
            (parsed_element_t*)malloc(sizeof(parsed_element_t));               \
        idx                  = 0;                                              \
        rule_result_t result = f(pet, MAP16(CALLIFY, __VA_ARGS__));            \
        if (result == RULE_FAILED) {                                           \
            free(pet);                                                         \
            return RULE_FAILED;                                                \
        }                                                                      \
        for (int i = 0; i < n; i++) {                                          \
            free_parsed_elem_no_content(stack_pop(stack));                     \
        }                                                                      \
        stack_push(stack, pet);                                                \
        return RULE_MATCHED;                                                   \
    }                                                                          \
    const parser_rule_entry_t M_CONCAT(                                        \
        f, _rule                                                               \
    ) = {.length = n, .func = M_CONCAT(f, _rule_func)};

#include "assemble/parsed_content.h"
#include "assemble/parser.h"

void free_parsed_elem_no_content(parsed_element_t* elem);
parsed_register_t* coerce_to_parsed_register_t(parsed_element_t* elem);
parsed_file_t* coerce_to_parsed_file_t(parsed_element_t* elem);
parsed_line_t* coerce_to_parsed_line_t(parsed_element_t* elem);
token_t* coerce_to_token_t(parsed_element_t* elem);
parsed_identifier_t* coerce_to_parsed_identifier_t(parsed_element_t* elem);
parsed_immediate_t* coerce_to_parsed_immediate_t(parsed_element_t* elem);
parsed_comma_t* coerce_to_parsed_comma_t(parsed_element_t* elem);
parsed_newline_t* coerce_to_parsed_newline_t(parsed_element_t* elem);
parsed_shift_t* coerce_to_parsed_shift_t(parsed_element_t* elem);
parsed_element_t* coerce_to_parsed_element_t(parsed_element_t* elem);
rs_rs_imm_opt_shift_t* coerce_to_rs_rs_imm_opt_shift_t(parsed_element_t* elem);
reg_reg_reg_opt_shift_t*
coerce_to_reg_reg_reg_opt_shift_t(parsed_element_t* elem);
rs_imm_opt_shift_t* coerce_to_rs_imm_opt_shift_t(parsed_element_t* elem);
reg_reg_opt_shift_t* coerce_to_reg_reg_opt_shift_t(parsed_element_t* elem);
reg_reg_reg_reg_t* coerce_to_reg_reg_reg_reg_t(parsed_element_t* elem);

typedef struct parser_rule_entry {
    int length;
    rule_result_t (*func)(parser_stack_t*);
} parser_rule_entry_t;

#endif // !PARSER_HELPERS_H
