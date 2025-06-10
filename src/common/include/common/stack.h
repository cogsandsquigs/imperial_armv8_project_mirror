#ifndef COMMON_STACK_H
#define COMMON_STACK_H

#include <stddef.h>
typedef struct stack {
    void** base;
    size_t len;
    size_t cap;
} stack_t;

stack_t new_stack();

void* stack_pop(stack_t* stack);
void stack_push(stack_t* stack, void* elem);
void* stack_get_at(stack_t* stack, size_t idx);

#endif // !COMMON_STACK_H
