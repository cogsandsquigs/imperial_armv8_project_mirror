#ifndef COMMON_STACK_H
#define COMMON_STACK_H

#include <stddef.h>
typedef struct cstack {
    void** base;
    size_t len;
    size_t cap;
} cstack_t;

cstack_t new_cstack();

void* cstack_pop(cstack_t* cstack);
void cstack_push(cstack_t* cstack, void* elem);
void* cstack_get_at(cstack_t* cstack, size_t idx);

#endif // !COMMON_STACK_H
