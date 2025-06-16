#ifndef ASM_COMPILE_INSTRUCTIONS_H
#define ASM_COMPILE_INSTRUCTIONS_H

#include "assemble/compiler.h"
#include "assemble/parsed_content.h"

// Compile a single parsed instruction to binary
uint32_t
compile_instruction(compiler_t* compiler, parsed_instruction_t instruction);

#endif // !ASM_COMPILE_INSTRUCTIONS_H
