#define _GNU_SOURCE
#include "assemble/assemble.h"
#include "assemble/compiler.h"
#include "assemble/mmap_file.h"
#include "common/argparse.h"
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, const char** argv) {
    argparse_t argparse;
    if (parse_arguments(argc, argv, "r", "wb+", &argparse) != 0) {
        return EXIT_FAILURE;
    }

    int result          = 0;
    compiler_t compiler = new_compiler(argparse.input, fileno(argparse.output));

    while (result == 0) {
        result = compile(&compiler);
    }

    if (result != EOF) {
        return result;
    }
    ftruncate(
        compiler.output.file_descriptor, compiler.output.len * sizeof(uint32_t)
    );
    return EXIT_SUCCESS;
}
