#include "common/array.h"
#include "common/utils.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

array_t new_array() {
    return (array_t){
        .length   = 0,
        .capacity = ARRAY_DEFAULT_CAPACITY,
        .data     = (void**)malloc(sizeof(void*) * ARRAY_DEFAULT_CAPACITY)
    };
}

void free_array(array_t array) {
    free((void*)array.data);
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
    void** new_data =
        (void**)realloc((void*)array->data, new_cap * sizeof(void*));
    if (new_data == nullptr) {
        return errno;
    }
    array->data     = new_data;
    array->capacity = new_cap;
    return 0;
}

int trim_array_capacity(array_t* array) {
    void** new_data =
        (void**)realloc((void*)array->data, array->length * sizeof(void*));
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
    array->data[array->length] = element;
    array->length++;
    return 0;
}
