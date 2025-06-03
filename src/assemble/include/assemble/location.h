#ifndef LOCATION_H
#define LOCATION_H

#include <stdint.h>

/// The location of a token in the source code.
typedef struct location {
    /// The starting index of the token's first character, inclusive.
    uint32_t start;

    /// The endinndex of the token, exclusive. So if the token has an end
    /// character at `n`, then this will be `n + 1`.
    uint32_t end;

    /// Column number of the token's first character in the source code.
    uint32_t column;

    /// The line number of the token's first character in the source code.
    uint32_t line;
} location_t;

/// Join two locations
location_t join_location(location_t const* loc_1, location_t const* loc_2);

#endif // !LOCATION_H
