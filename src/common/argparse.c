#include "common/argparse.h"
#include "common/utils.h"
#include <errno.h>
#include <stdio.h>

int parse_arguments(int argc, const char** argv, argparse_t* output) {
    if (argc < 2 || argc > 3) {
        UNUSED(fprintf(stderr, "%s", // NOLINT
                       "Please provide exactly one or two arguments.\n"));
        return -1;
    }

    output->input = fopen(argv[1], "r");
    if (output->input == nullptr) {
        perror("parse_arguments: input:");
        return errno;
    }

    if (argc == 3) {
        output->output = fopen(argv[2], "w+");
        if (output->output == nullptr) {
            perror("parse_arguments: output:");
            return errno;
        }
    } else {
        output->output = stdout;
    }

    return 0;
}
