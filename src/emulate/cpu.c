#include "common/bitints.h"
#include "common/instructions.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include <stddef.h>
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
int perform_branch_op(cpu_t* cpu, const branch_instruction_t* instruction) {
    // First, we need to check what type of branching operation it is.
    switch (instruction->distinguish.op0) {
        case 0b00: { // Unconditional branch, immediate
            cpu->pc += (int64_t)(instruction->imm.imm26 * 4); // Multiply by 4
                                                              // to get address.
            break;
        }

        case 0b11: { // Unconditional branch, register
            // Get value in register.
            uint64_t branch_address =
                get_register(cpu, instruction->reg.xn, true);
            cpu->pc = branch_address; // Set PC to the value in the register.
            break;
        }

        case 0b01: { // Conditional branch, immediate
            switch (instruction->cond.cond) {
                // Since the operation we do is the same, but conditional, we
                // just set a flag here to say if we branch.
                bool do_branch = false;

                case 0b0000: { // EQ (Equal)
                    do_branch = cpu->pstate.z_flag;
                    break;
                }

                case 0b0001: { // NE (Not Equal)
                    do_branch = (bool)(!cpu->pstate.z_flag);
                    break;
                }

                case 0b1010: { // GE (Sgined greater or equal)
                    do_branch = cpu->pstate.z_flag == cpu->pstate.v_flag;
                    break;
                }

                case 0b1011: { // LT (Signed less than)
                    do_branch = cpu->pstate.z_flag != cpu->pstate.v_flag;
                    break;
                }

                case 0b1100: { // GT (Signed greater than)
                    do_branch =
                        (bool)(!cpu->pstate.z_flag &&
                               cpu->pstate.z_flag == cpu->pstate.v_flag);
                    break;
                }

                case 0b1101: { // LE (Signed less than or equal)
                    do_branch =
                        (bool)!(!cpu->pstate.z_flag &&
                                cpu->pstate.z_flag == cpu->pstate.v_flag);
                    break;
                }

                case 0b1110: {        // AL (Always)
                    do_branch = true; // Always branch.
                    break;
                }

                default: {
                    do_branch = false; // Don't branch.
                }
            }

            // If we branch, then branch!
            if (do_branch) {
                // Get the immediate value to branch to.
                int64_t branch_address =
                    (int64_t)(instruction->cond.imm19 * 4); // Multiply by 4
                                                            // to get address.
                cpu->pc +=
                    branch_address; // Set PC to the value in the register.
            }

            break;
        }

        default: {
            return -1; // Error: unknown branch operation.
            break;
        }
    }

    return 0;
}
