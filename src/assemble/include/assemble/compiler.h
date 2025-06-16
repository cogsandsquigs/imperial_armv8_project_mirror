#ifndef ASSEMBLE_COMPILER_H
#define ASSEMBLE_COMPILER_H

#include "assemble/mmap_file.h"
#include "assemble/parser.h"
#include "common/map.h"
#include <stdio.h>

typedef struct needs_linking {
    size_t instruction_idx;
    size_t bit_offs;
    size_t divisor;
    size_t bit_len;
    char* name;
} needs_linking_t;

typedef struct known_label {
    size_t idx;
} known_label_t;

typedef struct compiler {
    asm_output_t output;
    parser_t parser;
    map_t needs_linking;
    map_t known_labels;
} compiler_t;

compiler_t new_compiler(FILE* input, int fd_output);

int compile(compiler_t* compiler);

#endif // !ASSEMBLE_COMPILER_H
