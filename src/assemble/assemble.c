#include "common/argparse.h"
#include "common/utils.h"

#include <stdlib.h>

int main(int argc, const char** argv) {
    argparse_t args;
    if (parse_arguments(argc, argv, &args) != 0) {
        exit(EXIT_FAILURE);
    }
    UNUSED(argc);
    UNUSED(argv);
    return EXIT_SUCCESS;
}
