#ifndef ASM_ERRORS_H
#define ASM_ERRORS_H

#include "assemble/location.h"

typedef struct lex_error {
    // Location of the error in the source code.
    location_t location;

    // TODO: Type of error (meh)
} lex_error_t;

#endif // !ASM_ERRORS_H
