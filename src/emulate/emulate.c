#include "common/utils.h"
#include "emulate/cpu.h"
#include <stdlib.h>

int main(int argc, char** argv) {
    UNUSED(argc);
    UNUSED(argv);

    // temporary!
    // TODO: Allow using custom input/output files.

    FILE* input  = stdin;
    FILE* output = stdout;

    emulate(input, output);


    return EXIT_SUCCESS;
}
