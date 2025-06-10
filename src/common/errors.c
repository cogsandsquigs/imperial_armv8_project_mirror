#include "common/errors.h"
#include "common/utils.h"
#include <stdio.h>
#include <stdlib.h>

void panic(const char* file, int line, const char* message) {
    UNUSED(fprintf(stderr, "%s:%i: %s\n", file, line, message));
    exit(EXIT_FAILURE);
}
