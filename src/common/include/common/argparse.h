#ifndef COMMON_ARGPARSE_H
#define COMMON_ARGPARSE_H

#include <stdio.h>

typedef struct argparse {
    FILE* input;
    FILE* output;
} argparse_t;

int parse_arguments(
    int argc,
    const char** argv,
    const char* restrict inp_mode,
    const char* restrict out_mode,
    argparse_t* output
);

#endif // !COMMON_ARGPARSE_H
