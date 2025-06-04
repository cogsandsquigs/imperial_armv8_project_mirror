#ifndef CPU_H
#define CPU_H

#include "common/instructions.h"

#include <stdint.h>
#include <stdio.h>

typedef struct pstate {
    bool n_flag; // Negative flag
    bool z_flag; // Zero flag
    bool c_flag; // Carry flag
    bool v_flag; // Overflow flag
} pstate_t;

/// The CPU that we emulate ARMv8-A assembly on.
///
/// WARN: The ZR register is not included in the CPU struct. This is because it
/// is just 0.
typedef struct cpu {
    /// The memory of the cpu, which will always be 2MB (or 2 * 2^20 bytes).
    ///
    /// NOLINTNEXTLINE: Yes it's a magic number, but overkill to specify var.
    uint8_t mem[2097152];

    /// The instructions in the CPU, that we are running.
    instruction_t* instructions;

    /// The integer registers for the CPU. As specified in the ARMv8-A spec, the
    /// whole register is referred to as `X<num>`, whereas the last 32 bits of
    /// the register are referred to as `W<num>`.
    ///
    /// NOTE: The X30 general-purpose register is used as the procedure call
    /// link register.
    ///
    /// WARN: When writing to the register, if we write to `W<num>`, the upper
    /// 32 bits are blanked to 0.
    ///
    /// NOLINTNEXTLINE: Yes it's a magic number, but overkill to specify var.
    uint64_t int_regs[31];

    /// The stack pointer for the CPU. This is `SP` in ARMv8-A.
    ///
    /// NOTE: Lower 32 bits can be referred to as WSP.
    uint64_t sp;

    /// The program counter for the CPU. This is `PC` in ARMv8-A.
    uint64_t pc;

    /// The PSTATE register, which stores program state information. This is
    /// used to store the condition flags and other state information.
    pstate_t pstate;
} cpu_t;

/// Performs an immediate data processing operation on the CPU.
int perform_dp_immediate_op(
    cpu_t* cpu,
    const dp_imm_instruction_t* instruction
);

/// Performs a data processing register operation on the CPU.
int perform_dp_register_op(cpu_t* cpu, const dp_reg_instruction_t* instruction);

/// Performs a data transfer operation on the CPU.
int perform_data_transfer_op(
    cpu_t* cpu,
    const data_transfer_instruction_t* instruction
);

/// Performs a branch operation on the CPU.
int perform_branch_op(cpu_t* cpu, const branch_instruction_t* instruction);

/// Emulates a binary program from `input`. Will output result to `output`.
int emulate(FILE* input, FILE* output);

#endif // !CPU_H
