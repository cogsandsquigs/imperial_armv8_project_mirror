#ifndef EMU_HELPERS_H
#define EMU_HELPERS_H

#include "common/bitints.h"
#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/cpu.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

/// Tries to read an instruction from binary.
int read_instruction(FILE* input, instruction_t* instruction);

/// Gets a register from the CPU, based on the size flag.
uint64_t get_register(const cpu_t* cpu, uint5_t reg, bool is_64_bit);

/// Sets a register in the CPU, based on the size flag.
///
/// NOTE: If `set_nz` is set, then we set the n and z flags. HOWEVER, this does
/// NOT set the c and v flags.
int set_register(
    cpu_t* cpu,
    uint5_t reg,
    uint64_t value,
    bool is_64_bit,
    bool set_nz
);

/// Run arithmetic operations on CPU
///
/// NOTE: `opcode` should be specified as such:
/// - 00: ADD
/// - 01: ADD and set flags
/// - 10: SUB
/// - 11: SUB and set flags
///
/// NOTE: `dest_reg` is the destination register, which is the register that
/// will store the result.
int do_arithmetic(
    cpu_t* cpu,
    arith_opc_t opcode,
    uint5_t dest_reg,
    uint64_t lhs,
    uint64_t rhs,
    bool is_64_bit
);

/// Check whether a data transfer instruction is a load or store.
bool is_data_transfer_load(data_transfer_instruction_t instruction);

/// Checke if an instruction is a register based instruction
bool is_data_transfer_register(data_transfer_instruction_t instruction);

/// Check if we need to write back an address to a register.
bool data_transfer_requires_write_back(data_transfer_instruction_t instruction);

/// Get address from a data transfer instruction.
uint64_t get_mem_address_data_transfer(
    cpu_t* cpu,
    data_transfer_instruction_t instruction
);

#endif // !EMU_HELPERS_H
