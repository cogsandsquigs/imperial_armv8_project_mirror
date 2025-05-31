#include "common/instructions.h"

/// Determines if we are a data processing instruction, immediate.
inline bool is_dp_imm_instruction(const instruction_t* instruction) {
    return ((instruction->distinguish.op0 & 0b1110U) ^ 0b1000U) == 0;
}

/// Determines if we are a data processing instruction, register.
inline bool is_dp_reg_instruction(const instruction_t* instruction) {
    return ((instruction->distinguish.op0 & 0b0111U) ^ 0b0101U) == 0;
}

/// Determines if we are a load/store instruction.
inline bool is_load_store_instruction(const instruction_t* instruction) {
    return ((instruction->distinguish.op0 & 0b0101U) ^ 0b0100U) == 0;
}

/// Determines if we are a branch instruction.
inline bool is_branch_instruction(const instruction_t* instruction) {
    return ((instruction->distinguish.op0 & 0b1110U) ^ 0b1010U) == 0;
}
