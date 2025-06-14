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

typedef struct parser_rule parser_rule_t;
typedef struct parser_rule {
    rule_result_t (*func)(parser_stack_t*);
    int length;
    parser_rule_t* next;
} parser_rule_t;

typedef struct parser {
    lexer_t lexer;
    parser_stack_t stack;
    parser_rule_t* head;
} parser_t;

typedef struct parser_rule_entry parser_rule_entry_t;
void add_rule(parser_t* parser, parser_rule_entry_t entry);

parser_t new_parser(FILE* input);

// TODO: better error feedback
int parse_line(parser_t* parser, parsed_line_t* line);

#endif // !ASSEMBLE_PARSER_H
