#include "assemble/lexing.h"
#include "assemble/parser.h"
#include "assemble/parser_rules.h"
#include "common/array.h"
#include "common/errors.h"
#include "common/stack.h"
#include <stdio.h>
#include <stdlib.h>

void add_rule(parser_t* parser, rule_result_t (*rule)(parser_stack_t*)) {
    if ((++parser->nrules) == parser->caprules) {
        parser->caprules *= 2;
        rule_result_t (**new_rules)(parser_stack_t*) =
            (rule_result_t(**)(parser_stack_t*))realloc(
                (void*)parser->rules,
                sizeof(rule_result_t (*)(parser_stack_t*)) * parser->caprules
            );
        if (new_rules == nullptr) {
            PANIC("realloc fail");
        }
        parser->rules = new_rules;
    }
    parser->rules[parser->nrules - 1] = rule;
}

parser_t new_parser(FILE* input) {
    parser_t result = {
        .nrules   = 0,
        .caprules = ARRAY_DEFAULT_CAPACITY,
        .rules    = (rule_result_t(**)(parser_stack_t*))malloc(
            sizeof(rule_result_t (*)(parser_stack_t*)) * ARRAY_DEFAULT_CAPACITY
        ),
        .stack = new_stack(),
        .lexer = new_lexer(input)
    };
    add_rules_to_parser(&result);
    return result;
}

int parse(parser_t parser, parsed_file_t* file) {
    token_t token;
    lex_error_t lex_err;
    int result = 0;
    while (!feof(parser.lexer.file)) {
        // update the stack
        result = next_token(&token, &(parser.lexer), &lex_err);
        if (result) {
            return result;
        }
        parsed_element_t* elem =
            (parsed_element_t*)malloc(sizeof(parsed_element_t));
        elem->kind  = (parsed_element_kind_t)token.type;
        elem->token = token;
        stack_push(&(parser.stack), elem);
        rule_result_t rule_result = RULE_FAILED;
        // iterate the rules while one of them matches
        do {
            rule_result = RULE_FAILED;
            for (size_t i = 0; i < parser.nrules; i++) {
                rule_result &= parser.rules[i](&(parser.stack));
            }
        } while (rule_result == RULE_MATCHED);
    }
}
