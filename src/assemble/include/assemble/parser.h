#ifndef ASSEMBLE_PARSER_H
#define ASSEMBLE_PARSER_H

#include "assemble/lexing.h"
#include "assemble/parsed_content.h"
#include "common/stack.h"
#include <stdio.h>

typedef cstack_t parser_stack_t;

typedef enum rule_result {
    RULE_MATCHED = 0,
    RULE_FAILED  = 1,
} rule_result_t;

typedef struct parser {
    lexer_t lexer;
    parser_stack_t stack;
    rule_result_t (**rules)(parser_stack_t*);
    size_t nrules;
    size_t caprules;
} parser_t;

void add_rule(parser_t* parser, rule_result_t (*rule)(parser_stack_t*));

parser_t new_parser(FILE* input);

// TODO: better error feedback
int parse(parser_t parser, parsed_file_t* file);

#endif // !ASSEMBLE_PARSER_H
