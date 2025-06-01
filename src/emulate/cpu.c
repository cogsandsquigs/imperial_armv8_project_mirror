#include "common/bitints.h"
#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include <stddef.h>
#include <stdint.h>

/// Performs an immediate data processing operation on the CPU.
// aurelia
int perform_dp_immediate_op(
    cpu_t* cpu,
    const dp_imm_instruction_t* instruction
) {
    switch ((dp_imm_opi_t) instruction->opi) {
        
        uint12_t temp = instruction->operand;

        // arithmetic operation
        case 0b010:
        dp_imm_arith_t operand = *(dp_imm_arith_t*)&temp;
        return do_arithmetic(
            cpu, 
            instruction->opc, 
            instruction->rd, 
            cpu->int_regs[operand.rn], 
            operand.imm12,
            instruction->is_64_bit
        );

        // wide move
        case 0b101:
        dp_imm_wmove_t operand2 = *(dp_imm_wmove_t*)&temp;        
        uint64_t value = (operand2.imm16) << (uint64_t) (operand2.hw * 16); // value of operand
        // movn
        if (instruction->opc == 0b00) {
            return set_register(
                cpu,
                instruction->rd,
                value ^ (uint64_t) 0xFFFFFFFFFFFFFFFF,
                instruction->is_64_bit,
                false
            );
        }
        // movz
        if (instruction->opc == 0b10) {
            return set_register(
                cpu,
                instruction->rd,
                value,
                instruction->is_64_bit,
                false
            );
        }
        // movk
        if (instruction->opc == 0b11) {
            uint64_t newval = get_register(cpu, instruction->rd, true);
            newval = newval | ((uint64_t) 0xFFFF << (operand2.hw * 16));
            newval = newval ^ ((uint64_t) 0xFFFF << (operand2.hw * 16));
            newval = newval | ((uint64_t) operand2.imm16 << (operand2.hw * 16));
            return set_register(
                cpu,
                instruction->rd,
                newval,
                instruction->is_64_bit,
                false
            );
        }
        return -1;
    }
}

/// Performs a data processing register operation on the CPU.
// noah
int perform_dp_register_op(
    cpu_t* cpu,
    const dp_reg_instruction_t* instruction
) {
    return -1;
}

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
    cpu_t* cpu,
    const data_transfer_sdt_instruction_t* instruction
) {
    uint64_t addr  = get_register(cpu, instruction->xn, instruction->is_64_bit);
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
    set_register(
        cpu, instruction->rt, *(uint64_t*)(&cpu->mem[addr]),
        instruction->is_64_bit, false
    );
    if (new_xm != addr) {
        set_register(
            cpu, instruction->xn, new_xm, instruction->is_64_bit, false
        );
    }
    return 0;
}

int perform_data_transfer_literal(
    cpu_t* cpu,
    const data_transfer_load_literal_instruction_t* instruction
) {
    // sign-extension is automatic for ints
    int21_t simm_value     = instruction->simm19 * 4;
    int64_t simm_ext_value = simm_value;
    uint64_t addr          = cpu->pc + simm_ext_value;
    uint64_t value         = *(uint64_t*)&(cpu->mem[addr]);
    set_register(cpu, instruction->rt, value, instruction->is_64_bit, false);

    return 0;
}

int perform_data_transfer_op(
    cpu_t* cpu,
    const data_transfer_instruction_t* instruction
) {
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
            cpu->pc = get_register(
                cpu, instruction->reg.xn,
                true
            ); // Set PC to the value in the register.

            break;
        }

        case 0b01: { // Conditional branch, immediate

            // Since the operation we do is the same, but conditional, we
            // just set a flag here to say if we branch.
            bool do_branch = false;

            switch (instruction->cond.cond) {

                case BRANCH_CONDITION_EQ: { // EQ (Equal)
                    do_branch = cpu->pstate.z_flag;
                    break;
                }

                case BRANCH_CONDITION_NE: { // NE (Not Equal)
                    do_branch = (bool)(!cpu->pstate.z_flag);
                    break;
                }

                case BRANCH_CONDITION_GE: { // GE (Sgined greater or equal)
                    do_branch = cpu->pstate.n_flag == cpu->pstate.v_flag;
                    break;
                }

                case BRANCH_CONDITION_LT: { // LT (Signed less than)
                    do_branch = cpu->pstate.n_flag != cpu->pstate.v_flag;
                    break;
                }

                case BRANCH_CONDITION_GT: { // GT (Signed greater than)
                    do_branch =
                        (bool)(!cpu->pstate.z_flag &&
                               cpu->pstate.n_flag == cpu->pstate.v_flag);
                    break;
                }

                case BRANCH_CONDITION_LE: { // LE (Signed less than or equal)
                    do_branch = (bool)!(
                        !cpu->pstate.z_flag &&
                        cpu->pstate.n_flag == cpu->pstate.v_flag
                    );
                    break;
                }

                case BRANCH_CONDITION_AL: { // AL (Always)
                    do_branch = true;       // Always branch.
                    break;
                }

                default: {
                    do_branch = false; // Don't branch.
                }
            }

            // If we branch, then branch!
            if (do_branch) {
                cpu->pc +=
                    (int64_t)(instruction->cond.imm19 * 4); // Multiply by 4
                                                            // to get address.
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
