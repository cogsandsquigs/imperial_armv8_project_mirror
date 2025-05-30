#include "emulate/cpu.h"

/// Performs an immediate data processing operation on the CPU.
// aurelia
int perform_dp_immediate_op(cpu_t* cpu,
    const dp_imm_instruction_t* instruction) {}

/// Performs a data processing register operation on the CPU.
// noah
int perform_dp_register_op(cpu_t* cpu, const dp_reg_instruction_t* instruction) {}

/// Performs a data transfer operation on the CPU.
// abbas
int perform_data_transfer_op(cpu_t* cpu,
     const data_transfer_instruction_t* instruction) {}

/// Performs a branch operation on the CPU.
// ian
int perform_branch_op(cpu_t* cpu, const branch_instruction_t* instruction) {}
