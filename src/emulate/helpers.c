#include "emulate/helpers.h"
#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/cpu.h"
#include <stdckdint.h>
#include <stdint.h>
#include <stdio.h>

/// Tries to read an instruction from binary.
int read_instruction(FILE* input, instruction_t* instruction) {
    // Read 4 bytes from the input file.
    size_t read_size = fread(instruction, sizeof(instruction_t), 1, input);

    // If we didn't read 4 bytes, then we return an error.
    if (read_size != 1) {
        return -1; // Error reading instruction.
    }

    // Return success.
    return 0;
}

/// Gets a register from the CPU, based on the size flag.
uint64_t get_register(const cpu_t* cpu, uint5_t reg, bool is_64_bit) {
    uint64_t value = 0;

    // If the register is 0b11111, it encodes for the zero register (ZR), so we
    // fetch that instead.
    //
    // WARN: Technically, if flags have been set, then we need to set/get the
    // SP register. However, the spec says we can ignore this.
    if (reg == 0b11111) {
        return 0; // ZR is always 0.
    }

    if (is_64_bit) {
        // 64-bit register.
        value = cpu->int_regs[reg];
    } else {
        // 32-bit register, so we need to zero-extend it.
        value = (uint64_t)(cpu->int_regs[reg] & 0xFFFFFFFFU);
    }

    return value;
}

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

) {
    // If the register is 0b11111, it encodes for the zero register (ZR), and
    // since that cannot be set, we ignore this.
    //
    // WARN: Technically, if flags have been set, then we need to set/get the
    // SP register. However, the spec says we can ignore this.
    if (reg != 0b11111) {
        if (is_64_bit) {
            // 64-bit register.
            cpu->int_regs[reg] = value;
        } else {
            // 32-bit register, so we need to truncate it.
            cpu->int_regs[reg] = (uint64_t)(value & 0xFFFFFFFFU);
        }
    }

    if (set_nz) {
        uint64_t sign_mask = 0;

        if (is_64_bit) {
            sign_mask = 0x8000000000000000U;
        } else {
            sign_mask = 0x80000000U;
        }

        cpu->pstate.n_flag = (value & sign_mask) != 0;
        cpu->pstate.z_flag = value == 0;
        //        cpu->pstate.c_flag = false;
        //        cpu->pstate.v_flag = false;
    }
    return 0;
}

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
) {

    // NOTE: Since rd could equal rn, and we need to check orig.
    // value of rn for checking carry and overflow, we store rn in a
    // temporary variable.
    uint64_t arith_value = 0;
    bool is_setting_flags =
        (bool)(opcode == ARITH_OPC_ADDS || opcode == ARITH_OPC_SUBS);
    bool is_unsigned_overflow = false;
    bool is_signed_overflow   = false;
    if (opcode == ARITH_OPC_ADD || opcode == ARITH_OPC_ADDS) {
        // ADD operation.

        if (is_64_bit) {
            is_unsigned_overflow =
                __builtin_add_overflow(lhs, rhs, &arith_value);
        } else {
            is_unsigned_overflow = __builtin_add_overflow(
                (uint32_t)(lhs), (uint32_t)(rhs), (uint32_t*)&arith_value
            );
        }
    } else if (opcode == ARITH_OPC_SUB || opcode == ARITH_OPC_SUBS) {
        // SUB operation.

        if (is_64_bit) {
            // test for signed underflow
            is_signed_overflow = __builtin_sub_overflow(
                (int64_t)lhs, (int64_t)rhs, (int64_t*)&arith_value
            );
            is_unsigned_overflow =
                __builtin_sub_overflow(lhs, rhs, &arith_value);
        } else {
            is_signed_overflow = __builtin_sub_overflow(
                (int32_t)lhs, (int32_t)rhs, (int32_t*)&arith_value
            );
            is_unsigned_overflow = __builtin_sub_overflow(
                (uint32_t)lhs, (uint32_t)rhs, (uint32_t*)&arith_value
            );
        }
    }

    set_register(cpu, dest_reg, arith_value, is_64_bit, is_setting_flags);

    // Now, we need to set cv flags.
    // Fortunately, with C23 the <stdckdint.h> library provides
    // checking add and subtract functions, so we can use those.

    /*
    if (is_64_bit) {
        if ((opcode == ARITH_OPC_ADDS && ckd_add(&arith_value, lhs, rhs)) ||
            (opcode == ARITH_OPC_SUBS && ckd_sub(&arith_value, lhs, rhs))) {
            cpu->pstate.c_flag = true;
            cpu->pstate.v_flag = true;
        }
    } else {
        if ((opcode == ARITH_OPC_ADDS &&
             ckd_add((uint32_t*)&arith_value, (uint32_t)lhs, (uint32_t)rhs)) ||
            (opcode == ARITH_OPC_SUBS &&
             ckd_sub((uint32_t*)&arith_value, (uint32_t)lhs, (uint32_t)rhs))) {
            cpu->pstate.c_flag = true;
            cpu->pstate.v_flag = true;
        }
    }
*/
    // Check for carries and overflows.
    /*
    if (is_64_bit) {
        if (opcode == ARITH_OPC_ADDS) {
            cpu->pstate.c_flag = rhs > UINT64_MAX - lhs; // Check for carry.
        } else if (opcode == ARITH_OPC_SUBS) {
            cpu->pstate.c_flag =
                __builtin_sub_overflow(lhs, rhs); // Check for carry.
        }

        if ((opcode == ARITH_OPC_ADDS && ckd_add(&arith_value, lhs, rhs)) ||
            (opcode == ARITH_OPC_SUBS && ckd_sub(&arith_value, lhs, rhs))) {
            cpu->pstate.v_flag = true;
        }

    } else {
        if (opcode == ARITH_OPC_ADDS) {
            cpu->pstate.c_flag = (uint32_t)rhs > UINT32_MAX - (uint32_t)lhs;
        } else if (opcode == ARITH_OPC_SUBS) {
            cpu->pstate.c_flag = (uint32_t)lhs < (uint32_t)rhs;
        }

        if ((opcode == ARITH_OPC_ADDS &&
             ckd_add((uint32_t*)&arith_value, (uint32_t)lhs, (uint32_t)rhs)) ||
            (opcode == ARITH_OPC_SUBS &&
             ckd_sub((uint32_t*)&arith_value, (uint32_t)lhs, (uint32_t)rhs))) {
            cpu->pstate.v_flag = true;
        }
    } */

    if (is_setting_flags) {
        cpu->pstate.n_flag =
            (bool)((((int)is_64_bit ? 0x8000000000000000U : 0x80000000U) &
                    arith_value) != 0);

        cpu->pstate.v_flag = is_signed_overflow;
        cpu->pstate.c_flag =
            (bool)((opcode == ARITH_OPC_ADDS) ? (int)is_unsigned_overflow
                                              : !is_unsigned_overflow);
        cpu->pstate.z_flag = arith_value == 0;
    }

    return 0;
}

/// Check whether a data transfer instruction is a load or store.
bool is_data_transfer_load(data_transfer_instruction_t instruction) {
    if (instruction.distinguish.is_sdt) {
        // Single data transfer instruction.
        return instruction.sdt.is_load;
    }

    // Load literal instruction.
    return true; // Always a load.
}

/// Checke if an instruction is a register based instruction
bool is_register_data_transfer(data_transfer_instruction_t instruction) {
    uint64_t is_register = instruction.sdt.offset & 0b100000000000U;

    return ((int)instruction.distinguish.is_sdt &&
            !instruction.sdt.is_unsigned_offset && is_register) != 0;
}

/// Check if we need to write back an address to a register.
bool data_transfer_requires_write_back(
    data_transfer_instruction_t instruction
) {
    if (instruction.distinguish.is_sdt) {
        // Single data transfer instruction.
        // If it's an unsigned offset, then we don't write back.
        if (instruction.sdt.is_unsigned_offset) {
            return false;
        }

        // If it's a register offset, then we don't write back. Otherwise,
        // we do
        return (bool)!is_register_data_transfer(instruction);
    }

    // Load literal instruction, so we don't write back.
    return false;
}

/// Get address from a data transfer instruction.
uint64_t get_mem_address_data_transfer(
    cpu_t* cpu,
    data_transfer_instruction_t instruction
) {
    if (instruction.distinguish.is_sdt) {
        // Single data transfer instruction.

        // If it's an unsigned offset, do unsigned offset addressing mode.
        if (instruction.sdt.is_unsigned_offset) {
            // Define uoffset, depending on size flag
            uint64_t uoffset = 0;

            if (instruction.sdt.is_64_bit) {
                uoffset =
                    (long long)instruction.sdt.offset * 8; // 64-bit offset.
            } else {
                uoffset =
                    (long long)instruction.sdt.offset * 4; // 32-bit offset.
            }

            // Unsigned offset addressing mode.
            return get_register(
                       cpu, instruction.sdt.xn, instruction.sdt.is_64_bit
                   ) +
                   uoffset;
        }

        // We know that it's not an unsigned offset now, so it must be
        // either a register offset or pre/post indexed addressing mode.
        // Check first bit of payload. If it's 1, then its Register offset.
        // If it's 0, then its pre/post indexed.

        if (is_register_data_transfer(instruction)) {
            // Cast the payload.
            uint64_t offset               = instruction.sdt.offset;
            sdt_register_offset_t payload = *(sdt_register_offset_t*)&offset;

            // If this is the case, then it's the value in Xn + the value in
            // Xm.
            return get_register(cpu, instruction.sdt.xn, true) +
                   get_register(cpu, payload.xm, true);
        }

        // Now we know it must be pre/post indexed addressing mode.

        // Cast the payload.
        uint64_t offset = instruction.sdt.offset;
        sdt_pre_post_index_offset_t payload =
            *(sdt_pre_post_index_offset_t*)&offset;

        if (payload.is_pre_indexed) {
            // Pre-indexed addressing mode.

            return get_register(
                       cpu, instruction.sdt.xn, instruction.sdt.is_64_bit
                   ) +
                   payload.simm9;
        }

        // Post-indexed addressing mode.
        return get_register(cpu, instruction.sdt.xn, instruction.sdt.is_64_bit);
    }

    // Load literal instruction.
    return (long long)instruction.load_literal.simm19 * 4; // Address is /4.
}
