#include "common/string.h"

#include <stdlib.h>
#include <string.h>

int is_whitespace(char chr) {
    return (chr == '\n' || chr == '\t' || chr == '\r' || chr == ' ');
}

char* trim_leading_whitespace(const char* string) {
    const char* new_head = string;
    while (*new_head && is_whitespace(*new_head)) {
        new_head++;
    }
    unsigned long new_len = strlen(string) - (new_head - string);
    char* result          = malloc(new_len + 1);
    strcpy(result, new_head);
    return result;
}

char* trim_trailing_whitespace(const char* string) {
    const char* new_end = string + strlen(string) - 1;
    while (new_end >= string && is_whitespace(*new_end)) {
        new_end--;
    }
    long new_len = new_end - string + 1;
    char* result = malloc(new_len + 1);
    strncpy(result, string, new_len);
    result[new_len] = '\0';
    return result;
}

char* trim_whitespace(const char* string) {
    const char* new_head = string;
    while (*new_head && is_whitespace(*new_head)) {
        new_head++;
    }
    const char* new_end = string + strlen(string) - 1;
    while (new_end >= new_head && is_whitespace(*new_end)) {
        new_end--;
    }
    long new_len = new_end - new_head + 1;
    char* result = malloc(new_len + 1);
    strncpy(result, new_head, new_len);
    result[new_len] = '\0';
    return result;
}
