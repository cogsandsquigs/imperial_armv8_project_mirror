#ifndef COMMON_STRING_H
#define COMMON_STRING_H

#include <stdbool.h>

// Is a character ASCII whitespace? (\n, \r, \t, or a space)
int is_whitespace(char chr);

/// returns a NEW string which is the old one with leading whitespace trimmed.
char* trim_leading_whitespace(const char* string);

/// return a NEW string which is the old one with trailing whitespace trimmed.
char* trim_trailing_whitespace(const char* string);

/// returns a NEW string which is the old one with both leading
/// and trailing whitespace trimmed.
char* trim_whitespace(const char* string);

#endif // !COMMON_STRING_H
