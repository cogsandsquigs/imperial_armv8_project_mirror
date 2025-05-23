#ifndef COMMON_ARRAY_H
#define COMMON_ARRAY_H

#include <stddef.h>
enum { ARRAY_DEFAULT_CAPACITY = 16 };

typedef struct array {
    size_t length;
    size_t capacity;
    unsigned long element_size;
    void* data;
} array_t;

/// Creates a new array.
array_t new_array(unsigned long element_size);

/// Deallocates (frees) the array. You must free each element individually if
/// needed first!!
void free_array(array_t array);

/// Ensures the array has capacity for at least length + additional_capacity
/// items. Returns non-zero on internal errors, for example a realloc failure.
int ensure_array_extended_by(array_t* array, unsigned long additional_capacity);

/// Ensures the array has overall capacity for at least requested_capacity
/// items. Returns non-zero on internal errors, for example a realloc failure.
int ensure_array_capacity(array_t* array, unsigned long requested_capacity);

/// Trims the array so capacity = length.
/// Returns non-zero on internal errors, for example a realloc failure.
int trim_array_capacity(array_t* array);

/// Adds *element (important! it's memcpy'd) to the end of array.
int array_append(array_t* array, void* element);

#endif // !COMMON_ARRAY_H
