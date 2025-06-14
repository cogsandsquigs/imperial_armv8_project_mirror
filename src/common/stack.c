#include "common/stack.h"
#include "common/array.h"
#include <stdlib.h>

cstack_t new_stack() {
    return (cstack_t){
        .base = (void**)malloc(sizeof(void*) * ARRAY_DEFAULT_CAPACITY),
        .len  = 0,
        .cap  = ARRAY_DEFAULT_CAPACITY
    };
}

void* stack_pop(cstack_t* cstack) {
    if (cstack->len == 0) {
        return nullptr;
    }
    return cstack->base[--cstack->len];
}

void stack_push(cstack_t* cstack, void* elem) {
    if (cstack->len == cstack->cap) {
        cstack->cap *= 2;
        cstack->base = (void**)realloc((void*)cstack->base, cstack->cap);
    }
    cstack->base[cstack->len++] = elem;
}

void* stack_get_at(cstack_t* cstack, size_t idx) {
    if (idx >= cstack->len) {
        return nullptr;
    }
    return cstack->base[cstack->len - idx - 1];
}
