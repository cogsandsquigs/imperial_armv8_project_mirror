#include "assemble/tokens.h"
#include <string.h>

bool token_streq(const token_t* token, const char* str) {
    if (token == nullptr || str == nullptr) {
        return false; // Null check
    }

    // Compare the token value with the string
    return strcmp(token->value, str) == 0;
}
