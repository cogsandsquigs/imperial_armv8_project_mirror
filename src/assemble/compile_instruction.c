#include "assemble/parsed_content.h"
#include <stdint.h>
#include "assemble/compile_instruction.h"


// helper to return zero reg with arbitrary location
static parsed_register_t zero_reg(bool is_64_bit){ return (parsed_register_t) {
    is_64_bit,
    0b11111,
    (location_t) {0, 0, 0, 0}                          
}; }

// ########## data processing instructions ##########

static uint32_t compile_parsed_add_family_instruction(
    parsed_add_family_instruction_t instruction,
    bool is_64_bit
) {
    uint32_t bin = 0;

    if (instruction.is_immediate_form) {
        if (!instruction.imm_form.has_shift) {
            instruction.imm_form.shift.shift_type = 0;
            instruction.imm_form.shift.distance = 0;
        }

        bin = bin | (uint32_t) (is_64_bit << 31); // setting sf

        uint32_t opc = 0b00;
        if (instruction.opcode == ADD) {opc = 0b00;}
        if (instruction.opcode == ADDS) {opc = 0b01;}
        if (instruction.opcode == SUB) {opc = 0b10;}
        if (instruction.opcode == SUBS) {opc = 0b11;}
        bin = bin | (uint32_t) (opc << 29);

        bin = bin | (uint32_t) ((uint32_t) 0b100 << 26); // bits 28-26 always 0b100

        bin = bin | (uint32_t) ((uint32_t) 0b010 << 23); // opi is 0b010 for imm arith

        bool sh = instruction.imm_form.has_shift
            && instruction.imm_form.shift.distance == 12;
        uint18_t operand = (uint18_t) sh << 17;
        uint12_t imm12 = instruction.imm_form.imm.unsigned_val;
        operand = operand | (uint18_t) (imm12 << 5);
        uint5_t rn = instruction.imm_form.rn.reg_idx;
        operand = operand | (uint18_t) rn;
        bin = bin | (uint32_t) ((uint32_t) operand << 5);

        bin = bin  (uint32_t) instruction.imm_form.rd.reg_idx;

        return bin;
    }
    else {
        if (!instruction.reg_form.has_shift) {
            instruction.reg_form.shift.shift_type = 0;
            instruction.reg_form.shift.distance = 0;
        }

        bin = bin | (uint32_t) (is_64_bit << 31); // setting sf

        uint32_t opc = 0b00;
        if (instruction.opcode == ADD) {opc = 0b00;}
        if (instruction.opcode == ADDS) {opc = 0b01;}
        if (instruction.opcode == SUB) {opc = 0b10;}
        if (instruction.opcode == SUBS) {opc = 0b11;}
        bin = bin | (uint32_t) (opc << 29);

        // M = 0, bits 27-25 = 0b101, opr = 0b1xx0
        bin = bin | (uint32_t) (0b01011000 << 21);

        // set the above xx bits in opr to shift type
        bin = bin | (uint32_t) (instruction.reg_form.shift.shift_type << 22);

        uint32_t rm = instruction.reg_form.rm.reg_idx;
        bin = bin | (uint32_t) (rm << 16);

        uint32_t operand = instruction.reg_form.shift.distance;
        bin = bin | (uint32_t) (operand << 10);

        uint32_t rn = instruction.reg_form.rn.reg_idx;
        bin = bin | (uint32_t) (rn << 5);

        bin = bin | (uint32_t) instruction.reg_form.rd.reg_idx;

        return bin;
    }
}

static uint32_t compile_parsed_cmp_neg_family_instruction(
    parsed_cmp_neg_family_instruction_t instruction,
    bool is_64_bit
) { // CMP and NEG form instructions are just ADD or SUB without storing result
    if (instruction.opcode == CMP) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (parsed_add_family_instruction_t) {
                    SUBS,
                    true,
                    .imm_form = {
                        zero_reg(is_64_bit),
                        instruction.imm_form.rn,
                        instruction.imm_form.imm,
                        instruction.imm_form.has_shift,
                        instruction.imm_form.shift
                    }
                },
                is_64_bit
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t) {
                SUBS,
                false,
                .reg_form = {
                    zero_reg(is_64_bit),
                    instruction.reg_form.rn,
                    instruction.reg_form.rm,
                    instruction.reg_form.has_shift,
                    instruction.reg_form.shift
                }
            },
            is_64_bit
        );       
    }

    if (instruction.opcode == CMN) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (parsed_add_family_instruction_t) {
                    ADDS,
                    true,
                    .imm_form = {
                        zero_reg(is_64_bit),
                        instruction.imm_form.rn,
                        instruction.imm_form.imm,
                        instruction.imm_form.has_shift,
                        instruction.imm_form.shift
                    }
                },
                is_64_bit
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t) {
                ADDS,
                false,
                .reg_form = {
                    zero_reg(is_64_bit),
                    instruction.reg_form.rn,
                    instruction.reg_form.rm,
                    instruction.reg_form.has_shift,
                    instruction.reg_form.shift
                }
            },
            is_64_bit
        );       
    }

    if (instruction.opcode == NEG) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (parsed_add_family_instruction_t) {
                    SUB,
                    true,
                    .imm_form = {
                        instruction.imm_form.rn,
                        zero_reg(is_64_bit),
                        instruction.imm_form.imm,
                        instruction.imm_form.has_shift,
                        instruction.imm_form.shift
                    }
                },
                is_64_bit
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t) {
                SUB,
                false,
                .reg_form = {
                    instruction.reg_form.rn,
                    zero_reg(is_64_bit),
                    instruction.reg_form.rm,
                    instruction.reg_form.has_shift,
                    instruction.reg_form.shift
                }
            },
            is_64_bit
        );       
    }

    // final case opcode == NEGS
    if (instruction.is_immediate_form) {
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t) {
                SUBS,
                true,
                .imm_form = {
                    instruction.imm_form.rn,
                    zero_reg(is_64_bit),
                    instruction.imm_form.imm,
                    instruction.imm_form.has_shift,
                    instruction.imm_form.shift
                }
            },
            is_64_bit
        );
    }
    return compile_parsed_add_family_instruction(
        (parsed_add_family_instruction_t) {
            SUBS,
            false,
            .reg_form = {
                instruction.reg_form.rn,
                zero_reg(is_64_bit),
                instruction.reg_form.rm,
                instruction.reg_form.has_shift,
                instruction.reg_form.shift
            }
        },
        is_64_bit
    );       
}

static uint32_t compile_parsed_and_family_instruction(
    parsed_and_family_instruction_t instruction,
    bool is_64_bit
) {
    if (!instruction.payload.has_shift) {
        instruction.payload.shift.shift_type = 0;
        instruction.payload.shift.distance = 0;
    }

    uint32_t bin = (uint32_t) (is_64_bit << 31); // setting sf

    uint32_t opc = 0b00;
    uint32_t n = 0;
    if (instruction.opcode == AND) {opc = 0b00; n = 0;}
    if (instruction.opcode == BIC) {opc = 0b00; n = 1;}
    if (instruction.opcode == ORR) {opc = 0b01; n = 0;}
    if (instruction.opcode == ORN) {opc = 0b01; n = 1;}
    if (instruction.opcode == EOR) {opc = 0b10; n = 0;}
    if (instruction.opcode == EON) {opc = 0b10; n = 1;}
    if (instruction.opcode == ANDS) {opc = 0b11; n = 0;}
    if (instruction.opcode == BICS) {opc = 0b11; n = 1;}
    bin = bin | (uint32_t) (opc << 29);

    // M = 0, bits 27-25 = 0b101
    bin = bin | (uint32_t) (0b0101 << 25);

    // setting opr = 0b0xxn, with xx being the shift type
    bin = bin | (uint32_t) (instruction.payload.shift.shift_type << 22);
    bin = bin | (uint32_t) (n << 21);

    uint32_t rm = instruction.payload.rm.reg_idx;
    bin = bin | (uint32_t) (rm << 16);

    uint32_t operand = instruction.payload.shift.distance;
    bin = bin | (uint32_t) (operand << 10);

    uint32_t rn = instruction.payload.rn.reg_idx;
    bin = bin | (uint32_t) (rn << 5);

    bin = bin | (uint32_t) instruction.payload.rd.reg_idx;

    return bin;
}

static uint32_t compile_parsed_tst_family_instruction(
    parsed_tst_family_instruction_t instruction,
    bool is_64_bit
) { // TST is the same as ANDS without storing the result
    return compile_parsed_and_family_instruction(
        (parsed_and_family_instruction_t) {
            ANDS,
            (reg_reg_reg_opt_shift_t) {
                zero_reg(is_64_bit),
                instruction.payload.rn,
                instruction.payload.rm,
                instruction.payload.has_shift,
                instruction.payload.shift
            }
        },
        is_64_bit
    );
}

static uint32_t compile_parsed_movk_family_instruction(
    parsed_movk_family_instruction_t instruction,
    bool is_64_bit
) {
    if (!instruction.payload.has_shift) {
        instruction.payload.shift.distance = 0;
    }

    uint32_t bin = is_64_bit << 31; // setting sf

    uint32_t opc = 0b00;
    if (instruction.opcode == MOVN) {opc = 0b00;}
    if (instruction.opcode == MOVZ) {opc = 0b10;}
    if (instruction.opcode == MOVK) {opc = 0b11;}
    bin = bin | (uint32_t) (opc << 29);

    bin = bin | (uint32_t) ((uint32_t) 0b100 << 26); // bits 28-26 always 0b100

    bin = bin | (uint32_t) ((uint32_t) 0b101 << 23); // opi is 0b010 for wide move

    uint32_t hw = instruction.payload.shift.distance / 16;
    uint18_t operand = (uint18_t) hw << 16;
    uint18_t imm16 = instruction.payload.imm.unsigned_val;
    operand = operand | imm16;
    bin = bin | (uint32_t) ((uint32_t) operand << 5);

    bin = bin | (uint32_t) instruction.payload.rn.reg_idx;

    return bin;
}

static uint32_t compile_parsed_mov_movn_instruction(
    parsed_mov_movn_instruction_t instruction,
    bool is_64_bit
) {
    if (instruction.opcode == MOV) {
        return compile_parsed_and_family_instruction(
            (parsed_and_family_instruction_t) {
                ORR,
                (reg_reg_reg_opt_shift_t) {
                    instruction.payload.rn,
                    zero_reg(is_64_bit),
                    instruction.payload.rm,
                    false,
                    instruction.payload.shift
                }
            },
            is_64_bit
        );
    }

    // if opcode == MVN
    return compile_parsed_and_family_instruction(
        (parsed_and_family_instruction_t) {
            ORN,
            (reg_reg_reg_opt_shift_t) {
                instruction.payload.rn,
                zero_reg(is_64_bit),
                instruction.payload.rm,
                instruction.payload.has_shift,
                instruction.payload.shift
            }
        },
        is_64_bit
    );
}

static uint32_t compile_parsed_madd_msub_instruction(
    parsed_madd_msub_instruction_t instruction,
    bool is_64_bit
) {
    uint32_t bin = is_64_bit << 31; // setting sf

    // bits 30-21 are always this for a multiplication
    bin = bin | (uint32_t) (0b0011011000 << 21);

    uint32_t rm = instruction.payload.rm.reg_idx;
    bin = bin | (uint32_t) (rm << 16);

    bool x = instruction.opcode == MSUB; // 1 for MSUB, 0 for MADD
    bin = bin | (uint32_t) (x << 15);

    uint32_t ra = instruction.payload.ra.reg_idx;
    bin = bin | (uint32_t) (ra << 10);

    uint32_t rn = instruction.payload.rn.reg_idx;
    bin = bin | (uint32_t) (rn << 5);

    bin = bin | (uint32_t) instruction.payload.rd.reg_idx;

    return bin;
}

static uint32_t compile_parsed_mul_mneg_instruction(
    parsed_mul_mneg_instruction_t instruction,
    bool is_64_bit
) {
    if (instruction.opcode == MUL) {
        return compile_parsed_madd_msub_instruction(
            (parsed_madd_msub_instruction_t) {
                MADD,
                (reg_reg_reg_reg_t) {
                    instruction.payload.rd,
                    instruction.payload.rn,
                    instruction.payload.rm,
                    zero_reg(is_64_bit)
                }
            },
            is_64_bit
        );
    }

    // if opcode == MNEG
    return compile_parsed_madd_msub_instruction(
        (parsed_madd_msub_instruction_t) {
            MSUB,
            (reg_reg_reg_reg_t) {
                instruction.payload.rd,
                instruction.payload.rn,
                instruction.payload.rm,
                zero_reg(is_64_bit)
            }
        },
        is_64_bit
    );
}

// ########## branching instructions ##########

static uint32_t compile_parsed_b_family_instruction(
    parsed_b_family_instruction_t instruction
) {
    if (instruction.opcode == B) {
        uint32_t bin = 0b000101 << 26; // unconditional branch starts with this
        bin = bin | (uint26_t) instruction.literal.value;
    }

    // all conditional branches considered below
    uint32_t bin = 0b01010100 << 24; // conditional branch starts with this
    bin = bin | (uint23_t) ((uint19_t) instruction.literal.value << 5);

    // bit 4 always 0
    if (instruction.opcode == BEQ) {
        return bin; // cond = 0b0000, no need for operation
    }
    if (instruction.opcode == BNE) {
        return bin | 0b0001;
    }
    if (instruction.opcode == BGE) {
        return bin | 0b1010;
    }
    if (instruction.opcode == BLT) {
        return bin | 0b1011;
    }
    if (instruction.opcode == BGT) {
        return bin | 0b1100;
    }
    if (instruction.opcode == BLE) {
        return bin | 0b1101;
    }
    if (instruction.opcode == BAL) {
        return bin | 0b1110;
    }
}

static uint32_t compile_parsed_br_instruction(
    parsed_br_instruction_t instruction
) {
    uint32_t bin = 0b1101011000011111000000 << 10;
    return bin | (uint32_t) ((uint10_t) instruction.reg.reg_idx << 5);
}
