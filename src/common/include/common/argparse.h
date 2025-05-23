#ifndef COMMON_ARGPARSE_H
#include <stdio.h>

typedef struct argparse {
    FILE* input;
    FILE* output;
} argparse_t;

int parse_arguments(int argc, const char** argv, argparse_t* output);

#endif // !COMMON_ARGPARSE_H
