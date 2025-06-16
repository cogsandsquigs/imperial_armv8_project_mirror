#define _GNU_SOURCE
#include "assemble/mmap_file.h"
#include "common/array.h"
#include "common/errors.h"
#include "common/instructions.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int new_asm_output(int file_descriptor, asm_output_t* output) {
    // can't pull this on 0, 1 or 2
    if (file_descriptor < 3) {
        PANIC("invalid file passed");
    }
    TRY_NOPTR(ftruncate(
        file_descriptor, ARRAY_DEFAULT_CAPACITY * sizeof(instruction_t)
    ));
    instruction_t* output_ptr = mmap(
        nullptr, ARRAY_DEFAULT_CAPACITY * sizeof(instruction_t),
        PROT_READ | PROT_WRITE, MAP_SHARED, file_descriptor, 0
    );
    if (!output_ptr) {
        return -1;
    }
    output->output          = output_ptr;
    output->cap             = ARRAY_DEFAULT_CAPACITY;
    output->len             = 0;
    output->file_descriptor = file_descriptor;
    return 0;
}

int append_instruction(asm_output_t* output, instruction_t instruction) {
    if (output->cap == output->len) {
        TRY_NOPTR(ftruncate(
            output->file_descriptor, output->cap * sizeof(instruction_t) * 2
        ));
#ifdef __APPLE__
        TRY_NOPTR(munmap(output->output, output->cap * sizeof(instruction_t)));
        output->output = mmap(
            nullptr, output->cap * sizeof(instruction_t) * 2,
            PROT_READ | PROT_WRITE, MAP_SHARED, output->file_descriptor, 0
        );
        if (!output->output) {
            return -1;
        }
#elif defined __linux__
        output->output = mremap(
            output->output, output->cap * sizeof(instruction_t),
            output->cap * sizeof(instruction_t) * 2, MREMAP_MAYMOVE
        );
#else
#error "this is a bad platform"
#endif
        if (!output) {
            return -1;
        }
        output->cap *= 2;
    }
    output->output[output->len++] = instruction;
    return 0;
}

int finalize(asm_output_t* output) {
    TRY_NOPTR(munmap(output->output, output->cap * sizeof(instruction_t)));
    return 0;
}
