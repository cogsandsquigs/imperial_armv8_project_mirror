#include "emulate/cpu.h"
#include "common/bitints.h"
#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/helpers.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/// Performs an immediate data processing operation on the CPU.
// aurelia
int perform_dp_immediate_op(
    cpu_t* cpu,
    const dp_imm_instruction_t* instruction
) {
    switch ((dp_imm_opi_t)instruction->opi) {

        // arithmetic operation
        case 0b010:
            uint18_t temp          = (instruction->operand);
            dp_imm_arith_t operand = *(dp_imm_arith_t*)&temp;
            return do_arithmetic(
                cpu, instruction->opc, instruction->rd,
                get_register(cpu, operand.rn, instruction->is_64_bit),
                operand.imm12 << (uint64_t)(operand.sh * 12),
                instruction->is_64_bit
            );

        // wide move
        case 0b101:
            temp                    = (instruction->operand);
            dp_imm_wmove_t operand2 = *(dp_imm_wmove_t*)&temp;
            uint64_t value          = operand2.imm16;
            value = value << (uint64_t)(operand2.hw * 16); // value of operand
            // movn
            if (instruction->opc == 0b00) {
                return set_register(
                    cpu, instruction->rd, value ^ (uint64_t)0xFFFFFFFFFFFFFFFF,
                    instruction->is_64_bit, false
                );
            }
            // movz
            if (instruction->opc == 0b10) {
                return set_register(
                    cpu, instruction->rd, value, instruction->is_64_bit, false
                );
            }
            // movk
            if (instruction->opc == 0b11) {
                uint64_t newval = get_register(cpu, instruction->rd, true);
                newval = newval | ((uint64_t)0xFFFF << (operand2.hw * 16));
                newval = newval ^ ((uint64_t)0xFFFF << (operand2.hw * 16));
                newval =
                    newval | ((uint64_t)operand2.imm16 << (operand2.hw * 16));
                return set_register(
                    cpu, instruction->rd, newval, instruction->is_64_bit, false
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
    bool is_64_bit = instruction->is_64_bit;
    uint64_t rn    = get_register(cpu, instruction->rn, is_64_bit);
    uint64_t rm    = get_register(cpu, instruction->rm, is_64_bit);
    if (instruction->m) {
        // Multiplication
        uint6_t tmp          = instruction->operand;
        dp_reg_mul_t operand = *(dp_reg_mul_t*)&tmp;
        uint64_t ra          = get_register(cpu, operand.ra, is_64_bit);
        uint64_t product     = rn * rm;
        if (operand.x) {
            product = -product;
        }
        set_register(cpu, instruction->rd, ra + product, is_64_bit, false);
        return 0;
    }
    // Creating op2 by shifting rm
    uint64_t op2 = 0;
    uint6_t oper = instruction->operand;
    if (is_64_bit) {
        switch (instruction->shift) {
            case 0b00: {
                op2 = rm << oper;
                break;
            }
            case 0b01: {
                op2 = rm >> oper;
                break;
            }
            case 0b10: {
                int64_t temp = rm;
                op2          = temp >> oper;
                break;
            }
            case 0b11: {
                op2 = (rm >> oper) | (rm << (64 - oper));
                break;
            }
        }
    } else {
        switch (instruction->shift) {
            case 0b00: {
                uint32_t temp = rm;
                op2           = temp << oper;
                break;
            }
            case 0b01: {
                uint32_t temp = rm;
                op2           = temp >> oper;
                break;
            }
            case 0b10: {
                int32_t temp = rm;
                op2          = temp >> oper;
                break;
            }
            case 0b11: {
                uint32_t temp = rm;
                op2           = (temp >> oper) | (temp << (32 - oper));
                break;
            }
        }
    }
    if (instruction->is_arith) {
        // Arithmetic
        do_arithmetic(
            cpu, instruction->opc, instruction->rd, rn, op2, is_64_bit
        );
        return 0;
    } else {
        // Logic
        uint64_t product  = 0;
        bool update_flags = false;
        if (instruction->n) {
            op2 = ~op2;
        }
        switch (instruction->opc) {
            case 0b00: {
                product = rn & op2;
                break;
            }
            case 0b01: {
                product = rn | op2;
                break;
            }
            case 0b10: {
                product = rn ^ op2;
                break;
            }
            case 0b11: {
                product      = rn & op2;
                update_flags = true;
                break;
            }
        }
        set_register(cpu, instruction->rd, product, is_64_bit, update_flags);
        return 0;
    }
}

/// Performs a data transfer operation on the CPU.
// abbas
int perform_data_transfer_sdt(
    cpu_t* cpu,
    const data_transfer_sdt_instruction_t* instruction
) {
    uint64_t addr  = get_register(cpu, instruction->xn, instruction->is_64_bit);
    bool writeback = false;
    uint64_t new_xn      = addr;
    int12_t offset_value = instruction->offset;
    if (instruction->is_unsigned_offset) {
        addr += (int64_t)offset_value * (instruction->is_64_bit ? 8 : 4);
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
            writeback = true;
            new_xn += (int9_t)offset_decoded->simm9;
            if (offset_decoded->is_pre_indexed) {
                addr = new_xn;
            }
        }
    }
    if (instruction->is_load) {
        set_register(
            cpu, instruction->rt, *(uint64_t*)(&cpu->mem[addr]),
            instruction->is_64_bit, false
        );
    } else {
        if (instruction->is_64_bit) {
            *(uint64_t*)(&cpu->mem[addr]) =
                get_register(cpu, instruction->rt, instruction->is_64_bit);
        } else {
            *(uint32_t*)(&cpu->mem[addr]) =
                get_register(cpu, instruction->rt, instruction->is_64_bit);
        }
    }
    if ((int)writeback) {
        set_register(
            cpu, instruction->xn, new_xn, instruction->is_64_bit, false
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
                    printf("EQ condition: %d\n", cpu->pstate.z_flag);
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
            } else {
                // Otherwise, increment PC by 4 to not loop here forever.
                cpu->pc += 4;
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

void print_out_state(const cpu_t cpu, FILE* output) {

    fprintf(output, "Registers:\n");
    for (int i = 0; i < 31; i++) { // Magic number 31 = num registers
        if (i < 10) {
            fprintf(output, "X0%i", i);
        } else {
            fprintf(output, "X%i", i);
        }
        fprintf(output, "%s", " = ");
        fprintf(output, "%llx\n", get_register(&cpu, i, true));
    }
    fprintf(output, "PC%s%x\n", " = ", cpu.pc);
    fprintf(
        output, "PSTATE : %c%c%c%c\n", cpu.pstate.n_flag ? 'N' : '-',
        cpu.pstate.z_flag ? 'Z' : '-', cpu.pstate.c_flag ? 'C' : '-',
        cpu.pstate.v_flag ? 'V' : '-'
    );
    fprintf(output, "Non-zero memory:\n");
    for (uint32_t* i = (uint32_t*)cpu.mem;
         i < (uint32_t*)cpu.mem + (2097152 / sizeof(uint32_t)); i += 1) {
        if (*i != 0) {
            fprintf(output, "0x%lx: %x\n", 4 * (i - (uint32_t*)cpu.mem), *i);
        }
    }
}

int emulate(FILE* input, FILE* output) {
    // Get the size of the file, truncate to 32-bits
    // Go to end
    if (fseek(input, 0L, SEEK_END)) {
        perror("emulate: input file fseek");
        return 1;
    }
    // Get the size
    size_t file_size = ftell(input);
    // rewind
    if (fseek(input, 0L, SEEK_SET)) {
        perror("emulate: input file fseek");
        return 1;
    }

    size_t instruction_count = file_size / 4;

    cpu_t cpu                = {
                       .mem = {0}, // Initialize memory to 0s.
                       .pc  = 0,
                       .sp  = 0,
                       .pstate =
            {.c_flag = false, .v_flag = false, .z_flag = true, .n_flag = false}
    }; // Initialize CPU to 0s.

    // Read input as uint32s/instruction_ts into cpu.
    size_t num_read = fread(
        (instruction_t*)cpu.mem, sizeof(instruction_t), instruction_count, input
    );

    while (*(uint32_t*)&cpu.mem[cpu.pc] != 0x8a000000U) {
        if (is_dp_imm_instruction((instruction_t*)&cpu.mem[cpu.pc])) {
            perform_dp_immediate_op(
                &cpu, (dp_imm_instruction_t*)&cpu.mem[cpu.pc]
            );
        } else if (is_dp_reg_instruction((instruction_t*)&cpu.mem[cpu.pc])) {
            perform_dp_register_op(
                &cpu, (dp_reg_instruction_t*)&cpu.mem[cpu.pc]
            );
        } else if (is_load_store_instruction(
                       (instruction_t*)&cpu.mem[cpu.pc]
                   )) {
            perform_data_transfer_op(
                &cpu, (data_transfer_instruction_t*)&cpu.mem[cpu.pc]
            );
        } else if (is_branch_instruction((instruction_t*)&cpu.mem[cpu.pc])) {
            perform_branch_op(&cpu, (branch_instruction_t*)&cpu.mem[cpu.pc]);

            continue;
        } else {
            break;
        }

        cpu.pc += 4;
    }

    print_out_state(cpu, output);

    if (fclose(input)) {
        perror("emulate: input file fclose");
        return -1;
    }

    if (fclose(output)) {
        perror("emulate: output file fclose");
        return -1;
    }

    return 0;
}
