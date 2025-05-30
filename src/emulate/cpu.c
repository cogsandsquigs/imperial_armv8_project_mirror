#include "emulate/cpu.h"
#include "common/bitints.h"
#include "common/instructions.h"
#include "emulate/helpers.h"
#include <stdint.h>

/// Performs an immediate data processing operation on the CPU.
// aurelia
int perform_dp_immediate_op(cpu_t* cpu,
                            const dp_imm_instruction_t* instruction) {}

/// Performs a data processing register operation on the CPU.
// noah
int perform_dp_register_op(cpu_t* cpu,
                           const dp_reg_instruction_t* instruction) {}

inline uint64_t* find_register_or_sp(cpu_t* cpu, uint5_t reg_idx) {
    if (reg_idx == 0b11111) {
        return &(cpu->sp);
    }
    return &(cpu->int_regs[reg_idx]);
}
inline uint64_t maybe_clean_to_32_bits(int clean, uint64_t value) {
    return clean ? (value & 0xffffffff) : value;
}
/// Performs a data transfer operation on the CPU.
// abbas
int perform_data_transfer_sdt(
    cpu_t* cpu, const data_transfer_sdt_instruction_t* instruction) {
    uint64_t addr = get_register(cpu, instruction->xn, instruction->is_64_bit);
    uint5_t new_xm = addr;
    int12_t offset_value = instruction->offset;
    if (instruction->is_unsigned_offset) {
        addr += offset_value;
    } else {
        if ((instruction->offset & (0b1 << 11)) != 0) {
            // register offset
            sdt_register_offset_t* offset_decoded =
                (sdt_register_offset_t*)(&offset_value);
            addr +=
                get_register(cpu, offset_decoded->xm, instruction->is_64_bit);
        } else {
            sdt_pre_post_index_offset_t* offset_decoded =
                (sdt_pre_post_index_offset_t*)(&offset_value);
            new_xm += (int9_t)offset_decoded->simm9;
            if (offset_decoded->is_pre_indexed) {
                addr = new_xm;
            }
        }
    }
    set_register(cpu, instruction->rt, *(uint64_t*)(&cpu->mem[addr]),
                 instruction->is_64_bit, false);
    if (new_xm != addr) {
        set_register(cpu, instruction->xn, new_xm, instruction->is_64_bit,
                     false);
    }
    return 0;
}

int perform_data_transfer_literal(
    cpu_t* cpu, const data_transfer_load_literal_instruction_t* instruction) {
    // sign-extension is automatic for ints
    int21_t simm_value = instruction->simm19 * 4;
    int64_t simm_ext_value = simm_value;
    uint64_t addr = cpu->pc + simm_ext_value;
    uint64_t value = *(uint64_t*)&(cpu->mem[addr]);
    set_register(cpu, instruction->rt, value, instruction->is_64_bit, false);

    return 0;
}

int perform_data_transfer_op(cpu_t* cpu,
                             const data_transfer_instruction_t* instruction) {
    if (instruction->distinguish.is_sdt) {
        return perform_data_transfer_sdt(cpu, &(instruction->sdt));
    }
    return perform_data_transfer_literal(cpu, &(instruction->load_literal));
}

/// Performs a branch operation on the CPU.
// ian
int perform_branch_op(cpu_t* cpu, const branch_instruction_t* instruction) {}
