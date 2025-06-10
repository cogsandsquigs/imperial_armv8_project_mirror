#include "common/stack.h"
#include "common/array.h"
#include <stdlib.h>

stack_t new_stack() {
    return (stack_t){.base =
                         (void**)malloc(sizeof(void*) * ARRAY_DEFAULT_CAPACITY),
                     .len = 0,
                     .cap = ARRAY_DEFAULT_CAPACITY};
}

void* stack_pop(stack_t* stack) {
    if (stack->len == 0) {
        return nullptr;
    }
    return stack->base[--stack->len];
}

void stack_push(stack_t* stack, void* elem) {
    if (stack->len == stack->cap) {
        stack->cap *= 2;
        stack->base = (void**)realloc((void*)stack->base, stack->cap);
    }
    stack->base[stack->len++] = elem;
}

void* stack_get_at(stack_t* stack, size_t idx) {
    if (idx >= stack->len) {
        return nullptr;
    }
    return stack->base[idx];
}
