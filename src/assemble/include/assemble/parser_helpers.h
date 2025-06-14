#ifndef PARSER_HELPERS_H
#define PARSER_HELPERS_H

#include "common/utils.h"

#define TO_COERCE(x) M_CONCAT(coerce_to_, x)

// Given some function f(parsed_element_t*, alpha_t*, beta_t*, ...) (n alphas),
// that doesn't take ownership of any parameters
// build a function f_rule that is rule-compliant
// i.e. will match if we just parsed a beta, and before that an alpha
//
// Invoke this as RULEIFY(f, n, alpha_t, beta_t, ...)
#define RULEIFY(f, n, ...)                                                     \
    rule_result_t M_CONCAT(f, _rule_func)(parser_stack_t * stack) {            \
        return ruleify(                                                        \
            (rule_result_t (*)(parsed_element_t*, ...))f, stack, n,            \
            MAP16(TO_COERCE, __VA_ARGS__)                                      \
        );                                                                     \
    }                                                                          \
    const parser_rule_entry_t M_CONCAT(                                        \
        f, _rule                                                               \
    ) = {.length = n, .func = M_CONCAT(f, _rule_func)};

#include "assemble/parsed_content.h"
#include "assemble/parser.h"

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

rule_result_t ruleify(
    rule_result_t (*func)(parsed_element_t*, ...),
    parser_stack_t* stack,
    int n,
    ...
);

#endif // !PARSER_HELPERS_H
