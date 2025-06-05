#ifndef LOCATION_H
#define LOCATION_H

#include <stddef.h>

/// The location of a token in the source code.
typedef struct location {
    /// The starting index of the token's first character, inclusive.
    size_t start;

    /// The endinndex of the token, exclusive. So if the token has an end
    /// character at `n`, then this will be `n + 1`.
    size_t end;

    /// Column number of the token's first character in the source code.
    size_t column;

    /// The line number of the token's first character in the source code.
    size_t line;
} location_t;

/// Join two locations
location_t join_location(location_t const* loc_1, location_t const* loc_2);

#endif // !LOCATION_H
