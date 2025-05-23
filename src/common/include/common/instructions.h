#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <stdint.h>

/// A data processing instruction, immediate.
///
/// NOTE: bitpacked fields are little-endian from top to bottom, so first bit in
/// first field is LSB.
typedef struct dp_immediate_instruction {
    uint32_t rd       : 5;  // Destination register
    uint32_t operand  : 18; // Operand
    uint32_t opi      : 3;  // Operation immediate
    uint32_t _padding : 3;  // Padding, always is 0b100
    uint32_t opc      : 2;  // Opcode
    uint32_t sf       : 1;  // Size flag

} __attribute__((packed)) dp_instruction_t;

#endif // !INSTRUCTIONS_H
