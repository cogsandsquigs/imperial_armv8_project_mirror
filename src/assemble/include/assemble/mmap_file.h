#ifndef ASSEMBLE_MMAP_FILE
#define ASSEMBLE_MMAP_FILE

#include <stddef.h>
#include <stdint.h>

typedef struct asm_output {
    uint32_t* output;
    size_t len;
    size_t cap;
    int file_descriptor;
} asm_output_t;

int new_asm_output(int file_descriptor, asm_output_t* output);
int append_instruction(asm_output_t* output, uint32_t instruction);
int finalize(asm_output_t* output);

#endif // !ASSEMBLE_MMAP_FILE
