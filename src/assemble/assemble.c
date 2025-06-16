#include "assemble/assemble.h"
#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "common/argparse.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, const char** argv) {
    argparse_t argparse;
    if (parse_arguments(argc, argv, "r", "wb+", &argparse) != 0) {
        return EXIT_FAILURE;
    }

    int result = 0;
    parsed_line_t line;
    parser_t parser = new_parser(argparse.input);

    while (result == 0) {
        result = parse_line(&parser, &line);
    }
    if (result != EOF) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
