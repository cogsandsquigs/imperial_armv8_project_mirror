#include "assemble/parser.h"
#include "assemble/errors.h"
#include "assemble/lexing.h"
#include "assemble/parsed_content.h"
#include "assemble/parser_helpers.h"
#include "assemble/parser_rules.h"
#include "assemble/tokens.h"
#include "common/stack.h"
#include <stdio.h>
#include <stdlib.h>

void add_rule(parser_t* parser, parser_rule_entry_t entry) {
    // insertion it
    parser_rule_t** curr = &(parser->head);
    while (*curr && (*curr)->length > entry.length) {
        curr = &((*curr)->next);
    }
    parser_rule_t* new = (parser_rule_t*)malloc(sizeof(parser_rule_t));
    new->next          = *curr;
    new->length        = entry.length;
    new->func          = entry.func;
    *curr              = new;
}

parser_t new_parser(FILE* input) {
    parser_t result = {
        .stack = new_stack(),
        .lexer = new_lexer(input),
        .head  = nullptr,
    };
    add_rules_to_parser(&result);
    return result;
}

int parse_line(parser_t* parser, parsed_line_t* line) {
    token_t token;
    token.type = NEWLINE;
    lex_error_t lex_err;
    rule_result_t rule_result = RULE_FAILED;
    int result                = 0;
    // eat all the newlines
    while (!feof(parser->lexer.file) && token.type == NEWLINE) {
        result = next_token(&token, &(parser->lexer), &lex_err);
        if (result != 0) {
            return result;
        }
    }
    if (token.type == TOK_EOF || feof(parser->lexer.file)) {
        return EOF;
    }
    // eat and iterate until failure
    // or success
    while (token.type != TOK_EOF) {
        parsed_element_t* elem =
            (parsed_element_t*)malloc(sizeof(parsed_element_t));
        elem->kind  = (parsed_element_kind_t)token.type;
        elem->token = token;
        stack_push(&(parser->stack), elem);

        // iterate rules!
        // iterate the rules while one of them matches
        do {
            rule_result         = RULE_FAILED;
            parser_rule_t* curr = parser->head;
            while (curr != nullptr) {
                rule_result = curr->func(&(parser->stack));
                if (rule_result == RULE_MATCHED) {
                    break;
                }
                curr = curr->next;
            }
        } while (rule_result == RULE_MATCHED);

        // if we have a line to pull, pull it!
        if (parser->stack.len == 1 &&
            ((parsed_element_t*)(parser->stack.base[0]))->kind == PARSED_LINE) {
            parsed_element_t* elem =
                (parsed_element_t*)stack_pop(&(parser->stack));
            *line = *elem->line;
            free(elem);
            return 0;
        }

        result = next_token(&token, &(parser->lexer), &lex_err);
        if (result != 0) {
            return result;
        }
    }

    // just read an EOF; push a newline token onto the stack if there isn't
    // already one to signify the end
    parsed_element_t* possible_newline_elem =
        stack_get_at(&(parser->stack), parser->stack.len - 1);
    if (possible_newline_elem) {
        if ((int)possible_newline_elem->kind != NEWLINE &&
            possible_newline_elem->kind != PARSED_NEWLINE) {
            token.type = NEWLINE;
            parsed_element_t* newline_elem =
                (parsed_element_t*)malloc(sizeof(parsed_element_t));
            newline_elem->kind  = (parsed_element_kind_t)token.type;
            newline_elem->token = token;
            stack_push(&(parser->stack), newline_elem);
        }
    }

    // try once again
    do {
        rule_result         = RULE_FAILED;
        parser_rule_t* curr = parser->head;
        while (curr != nullptr) {
            rule_result = curr->func(&(parser->stack));
            if (rule_result == RULE_MATCHED) {
                break;
            }
            curr = curr->next;
        }
        // if we have a line to pull, pull it!
        if (parser->stack.len == 1 &&
            ((parsed_element_t*)(parser->stack.base[0]))->kind == PARSED_LINE) {
            *line = *(((parsed_element_t*)(parser->stack.base[0]))->line);
            stack_pop(&(parser->stack));
            return 0;
        }
    } while (rule_result == RULE_MATCHED);

    return 1;
}
