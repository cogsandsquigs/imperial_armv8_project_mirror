#include "common/array.h"
#include "common/utils.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

array_t new_array(unsigned long element_size) {
    return (array_t){.length       = 0,
                     .capacity     = ARRAY_DEFAULT_CAPACITY,
                     .element_size = element_size,
                     .data = malloc(element_size * ARRAY_DEFAULT_CAPACITY)};
}

void free_array(array_t array) {
    free(array.data);
}

int ensure_array_extended_by(
    array_t* array,
    unsigned long additional_capacity
) {
    return ensure_array_capacity(array, array->length + additional_capacity);
}

int ensure_array_capacity(array_t* array, unsigned long requested_capacity) {
    if (requested_capacity <= array->capacity) {
        return 0;
    }
    size_t new_cap = max(requested_capacity, array->capacity * 2);
    void* new_data = realloc(array->data, new_cap * array->element_size);
    if (new_data == nullptr) {
        return errno;
    }
    array->data     = new_data;
    array->capacity = new_cap;
    return 0;
}

int trim_array_capacity(array_t* array) {
    void* new_data = realloc(array->data, array->length * array->element_size);
    if (new_data == nullptr) {
        return errno;
    }
    array->data     = new_data;
    array->capacity = array->length;
    return 0;
}

int array_append(array_t* array, void* element) {
    int res = ensure_array_extended_by(array, 1);
    if (res != 0) {
        return res;
    }
    memcpy(
        ((char*)array->data) + // NOLINT
            (array->length * array->element_size),
        element, array->element_size
    );
    array->length++;
    return 0;
}
