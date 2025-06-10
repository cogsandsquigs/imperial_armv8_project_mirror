#include "common/argparse.h"
#include "common/utils.h"
#include "emulate/cpu.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, const char** argv) {
    argparse_t args;
    if (parse_arguments(argc, argv, "r", "w+", &args)) {
        return EXIT_FAILURE;
    }

    emulate(args.input, args.output);

    return EXIT_SUCCESS;
}
