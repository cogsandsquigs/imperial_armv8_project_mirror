#include "assemble/compile_instruction.h"
#include "assemble/compiler.h"
#include "assemble/parsed_content.h"
#include "assemble/tokens.h"
#include "common/array.h"
#include "common/bitints.h"
#include "common/errors.h"
#include "common/map.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// helper to return zero reg with arbitrary location
static parsed_register_t zero_reg(bool is_64_bit) {
    return (parsed_register_t){is_64_bit, 0b11111, (location_t){0, 0, 0, 0}};
}

// ########## data processing instructions ##########

static uint32_t compile_parsed_add_family_instruction(
    parsed_add_family_instruction_t instruction
) {
    uint32_t bin = 0;

    if (instruction.is_immediate_form) {
        if (!instruction.imm_form.has_shift) {
            instruction.imm_form.shift.shift_type = 0;
            instruction.imm_form.shift.distance   = 0;
        }
        bool is_64_bit = 
            instruction.imm_form.rd.is_64bit
            && instruction.imm_form.rn.is_64bit;

        bin          = bin | (uint32_t)(is_64_bit << 31); // setting sf

        uint32_t opc = 0b00;
        if (instruction.opcode == ADD) {
            opc = 0b00;
        }
        if (instruction.opcode == ADDS) {
            opc = 0b01;
        }
        if (instruction.opcode == SUB) {
            opc = 0b10;
        }
        if (instruction.opcode == SUBS) {
            opc = 0b11;
        }
        bin = bin | (uint32_t)(opc << 29);

        bin =
            bin | (uint32_t)((uint32_t)0b100 << 26); // bits 28-26 always 0b100

        bin = bin |
              (uint32_t)((uint32_t)0b010 << 23); // opi is 0b010 for imm arith

        bool sh = instruction.imm_form.has_shift &&
                  instruction.imm_form.shift.distance == 12;
        uint18_t operand = (uint18_t)sh << 17;
        uint18_t imm12   = instruction.imm_form.imm.unsigned_val;
        operand          = operand | (uint18_t)(imm12 << 5);
        uint5_t rn       = instruction.imm_form.rn.reg_idx;
        operand          = operand | (uint18_t)rn;
        bin              = bin | (uint32_t)((uint32_t)operand << 5);

        bin              = bin | (uint32_t)instruction.imm_form.rd.reg_idx;

        return bin;
    } else {
        if (!instruction.reg_form.has_shift) {
            instruction.reg_form.shift.shift_type = 0;
            instruction.reg_form.shift.distance   = 0;
        }
        bool is_64_bit = 
            instruction.reg_form.rd.is_64bit
            && instruction.reg_form.rm.is_64bit
            && instruction.reg_form.rn.is_64bit;

        bin          = bin | (uint32_t)(is_64_bit << 31); // setting sf

        uint32_t opc = 0b00;
        if (instruction.opcode == ADD) {
            opc = 0b00;
        }
        if (instruction.opcode == ADDS) {
            opc = 0b01;
        }
        if (instruction.opcode == SUB) {
            opc = 0b10;
        }
        if (instruction.opcode == SUBS) {
            opc = 0b11;
        }
        bin = bin | (uint32_t)(opc << 29);

        // M = 0, bits 27-25 = 0b101, opr = 0b1xx0
        bin = bin | (uint32_t)(0b01011000 << 21);

        // set the above xx bits in opr to shift type
        bin = bin | (uint32_t)(instruction.reg_form.shift.shift_type << 22);

        uint32_t rm      = instruction.reg_form.rm.reg_idx;
        bin              = bin | (uint32_t)(rm << 16);

        uint32_t operand = instruction.reg_form.shift.distance;
        bin              = bin | (uint32_t)(operand << 10);

        uint32_t rn      = instruction.reg_form.rn.reg_idx;
        bin              = bin | (uint32_t)(rn << 5);

        bin              = bin | (uint32_t)instruction.reg_form.rd.reg_idx;

        return bin;
    }
}

static uint32_t compile_parsed_cmp_neg_family_instruction(
    parsed_cmp_neg_family_instruction_t instruction
) { // CMP and NEG form instructions are just ADD or SUB without storing result
    if (instruction.opcode == CMP) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (
                    parsed_add_family_instruction_t
                ){SUBS, true,
                  .imm_form =
                      {zero_reg(true), instruction.imm_form.rn,
                       instruction.imm_form.imm, instruction.imm_form.has_shift,
                       instruction.imm_form.shift}}
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t){
                SUBS, false,
                .reg_form =
                    {zero_reg(true), instruction.reg_form.rn,
                     instruction.reg_form.rm, instruction.reg_form.has_shift,
                     instruction.reg_form.shift}
            }
        );
    }

    if (instruction.opcode == CMN) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (
                    parsed_add_family_instruction_t
                ){ADDS, true,
                  .imm_form =
                      {zero_reg(true), instruction.imm_form.rn,
                       instruction.imm_form.imm, instruction.imm_form.has_shift,
                       instruction.imm_form.shift}}
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t){
                ADDS, false,
                .reg_form =
                    {zero_reg(true), instruction.reg_form.rn,
                     instruction.reg_form.rm, instruction.reg_form.has_shift,
                     instruction.reg_form.shift}
            }
        );
    }

    if (instruction.opcode == NEG) {
        if (instruction.is_immediate_form) {
            return compile_parsed_add_family_instruction(
                (
                    parsed_add_family_instruction_t
                ){SUB, true,
                  .imm_form =
                      {instruction.imm_form.rn, zero_reg(true),
                       instruction.imm_form.imm, instruction.imm_form.has_shift,
                       instruction.imm_form.shift}}
            );
        }
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t){
                SUB, false,
                .reg_form =
                    {instruction.reg_form.rn, zero_reg(true),
                     instruction.reg_form.rm, instruction.reg_form.has_shift,
                     instruction.reg_form.shift}
            }
        );
    }

    // final case opcode == NEGS
    if (instruction.is_immediate_form) {
        return compile_parsed_add_family_instruction(
            (parsed_add_family_instruction_t){
                SUBS, true,
                .imm_form =
                    {instruction.imm_form.rn, zero_reg(true),
                     instruction.imm_form.imm, instruction.imm_form.has_shift,
                     instruction.imm_form.shift}
            }
        );
    }
    return compile_parsed_add_family_instruction(
        (parsed_add_family_instruction_t){
            SUBS, false,
            .reg_form =
                {instruction.reg_form.rn, zero_reg(true),
                 instruction.reg_form.rm, instruction.reg_form.has_shift,
                 instruction.reg_form.shift}
        }
    );
}

static uint32_t compile_parsed_and_family_instruction(
    parsed_and_family_instruction_t instruction
) {
    if (!instruction.payload.has_shift) {
        instruction.payload.shift.shift_type = 0;
        instruction.payload.shift.distance   = 0;
    }

    bool is_64_bit = 
        instruction.payload.rd.is_64bit
        && instruction.payload.rm.is_64bit
        && instruction.payload.rn.is_64bit;

    uint32_t bin = (uint32_t)(is_64_bit << 31); // setting sf

    uint32_t opc = 0b00;
    uint32_t n   = 0;
    if (instruction.opcode == AND) {
        opc = 0b00;
        n   = 0;
    }
    if (instruction.opcode == BIC) {
        opc = 0b00;
        n   = 1;
    }
    if (instruction.opcode == ORR) {
        opc = 0b01;
        n   = 0;
    }
    if (instruction.opcode == ORN) {
        opc = 0b01;
        n   = 1;
    }
    if (instruction.opcode == EOR) {
        opc = 0b10;
        n   = 0;
    }
    if (instruction.opcode == EON) {
        opc = 0b10;
        n   = 1;
    }
    if (instruction.opcode == ANDS) {
        opc = 0b11;
        n   = 0;
    }
    if (instruction.opcode == BICS) {
        opc = 0b11;
        n   = 1;
    }
    bin = bin | (uint32_t)(opc << 29);

    // M = 0, bits 27-25 = 0b101
    bin = bin | (uint32_t)(0b0101 << 25);

    // setting opr = 0b0xxn, with xx being the shift type
    bin         = bin | (uint32_t)(instruction.payload.shift.shift_type << 22);
    bin         = bin | (uint32_t)(n << 21);

    uint32_t rm = instruction.payload.rm.reg_idx;
    bin         = bin | (uint32_t)(rm << 16);

    uint32_t operand = instruction.payload.shift.distance;
    bin              = bin | (uint32_t)(operand << 10);

    uint32_t rn      = instruction.payload.rn.reg_idx;
    bin              = bin | (uint32_t)(rn << 5);

    bin              = bin | (uint32_t)instruction.payload.rd.reg_idx;

    return bin;
}

static uint32_t compile_parsed_tst_family_instruction(
    parsed_tst_family_instruction_t instruction
) { // TST is the same as ANDS without storing the result
    return compile_parsed_and_family_instruction(
        (
            parsed_and_family_instruction_t
        ){ANDS,
          (reg_reg_reg_opt_shift_t){zero_reg(true), instruction.payload.rn,
                                    instruction.payload.rm,
                                    instruction.payload.has_shift,
                                    instruction.payload.shift}}
    );
}

static uint32_t compile_parsed_movk_family_instruction(
    parsed_movk_family_instruction_t instruction
) {
    if (!instruction.payload.has_shift) {
        instruction.payload.shift.distance = 0;
    }

    bool is_64_bit = instruction.payload.rn.is_64bit;

    uint32_t bin = is_64_bit << 31; // setting sf

    uint32_t opc = 0b00;
    if (instruction.opcode == MOVN) {
        opc = 0b00;
    }
    if (instruction.opcode == MOVZ) {
        opc = 0b10;
    }
    if (instruction.opcode == MOVK) {
        opc = 0b11;
    }
    bin = bin | (uint32_t)(opc << 29);

    bin = bin | (uint32_t)((uint32_t)0b100 << 26); // bits 28-26 always 0b100

    bin = bin | (uint32_t)((uint32_t)0b101 << 23); // opi is 0b010 for wide move

    uint32_t hw      = instruction.payload.shift.distance / 16;
    uint18_t operand = (uint18_t)hw << 16;
    uint18_t imm16   = instruction.payload.imm.unsigned_val;
    operand          = operand | imm16;
    bin              = bin | (uint32_t)((uint32_t)operand << 5);

    bin              = bin | (uint32_t)instruction.payload.rn.reg_idx;

    return bin;
}

static uint32_t compile_parsed_mov_movn_instruction(
    parsed_mov_movn_instruction_t instruction
) {
    if (instruction.opcode == MOV) {
        return compile_parsed_and_family_instruction(
            (parsed_and_family_instruction_t){
                ORR, (reg_reg_reg_opt_shift_t){instruction.payload.rn,
                                               zero_reg(true),
                                               instruction.payload.rm, false,
                                               instruction.payload.shift}
            }
        );
    }

    // if opcode == MVN
    return compile_parsed_and_family_instruction(
        (
            parsed_and_family_instruction_t
        ){ORN,
          (reg_reg_reg_opt_shift_t){instruction.payload.rn, zero_reg(true),
                                    instruction.payload.rm,
                                    instruction.payload.has_shift,
                                    instruction.payload.shift}}
    );
}

static uint32_t compile_parsed_madd_msub_instruction(
    parsed_madd_msub_instruction_t instruction
) {
    bool is_64_bit = 
        instruction.payload.ra.is_64bit
        && instruction.payload.rd.is_64bit
        && instruction.payload.rm.is_64bit
        && instruction.payload.rn.is_64bit;

    uint32_t bin = is_64_bit << 31; // setting sf

    // bits 30-21 are always this for a multiplication
    bin         = bin | (uint32_t)(0b0011011000 << 21);

    uint32_t rm = instruction.payload.rm.reg_idx;
    bin         = bin | (uint32_t)(rm << 16);

    bool x      = instruction.opcode == MSUB; // 1 for MSUB, 0 for MADD
    bin         = bin | (uint32_t)(x << 15);

    uint32_t ra = instruction.payload.ra.reg_idx;
    bin         = bin | (uint32_t)(ra << 10);

    uint32_t rn = instruction.payload.rn.reg_idx;
    bin         = bin | (uint32_t)(rn << 5);

    bin         = bin | (uint32_t)instruction.payload.rd.reg_idx;

    return bin;
}

static uint32_t compile_parsed_mul_mneg_instruction(
    parsed_mul_mneg_instruction_t instruction
) {
    if (instruction.opcode == MUL) {
        return compile_parsed_madd_msub_instruction(
            (parsed_madd_msub_instruction_t){
                MADD,
                (reg_reg_reg_reg_t){instruction.payload.rd,
                                    instruction.payload.rn,
                                    instruction.payload.rm, zero_reg(true)}
            }
        );
    }

    // if opcode == MNEG
    return compile_parsed_madd_msub_instruction(
        (parsed_madd_msub_instruction_t){
            MSUB,
            (reg_reg_reg_reg_t){instruction.payload.rd, instruction.payload.rn,
                                instruction.payload.rm, zero_reg(true)}
        }
    );
}

// ########## branching instructions ##########

static uint32_t compile_parsed_b_family_instruction(
    parsed_b_family_instruction_t instruction,
    compiler_t* compiler
) {

    int32_t byte_offset = 0;
    known_label_t* label =
        map_find(compiler->known_labels, instruction.identifier.name);
    if (label) {
        byte_offset =
            ((int32_t)label->idx - ((int32_t)compiler->output.len * 4)) / 4;
        // AURELIA: please put this byte offset into the instruction somehow
        // probably needs to be divided by 4
    } else {
        needs_linking_t* todo = malloc(sizeof(needs_linking_t));

        todo->name            = strdup(instruction.identifier.name);
        todo->instruction_idx = compiler->output.len;
        // AURELIA: please fill out these bottom two idk what to put here
        if (instruction.opcode == B) {
            todo->bit_len  = 26;
            todo->bit_offs = 0;
        } else {
            todo->bit_len  = 19;
            todo->bit_offs = 5;
        }
        // I think this should be 4
        todo->divisor = 4;
        array_t* arr =
            map_find(compiler->needs_linking, instruction.identifier.name);
        if (!arr) {
            arr  = malloc(sizeof(array_t));
            *arr = new_array();
            map_insert(&(compiler->needs_linking), todo->name, arr);
        }
        array_append(arr, todo);
    }

    if (instruction.opcode == B) {
        uint32_t bin = 0b000101 << 26; // unconditional branch starts with this
        return bin | (uint26_t)byte_offset;
    }

    // all conditional branches considered below
    uint32_t bin = 0b01010100 << 24; // conditional branch starts with this

    bin          = bin | (uint32_t)((uint19_t)byte_offset << 5);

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

static uint32_t
compile_parsed_br_instruction(parsed_br_instruction_t instruction) {
    uint32_t bin = 0b1101011000011111000000 << 10;
    return bin | (uint32_t)((uint10_t)instruction.reg.reg_idx << 5);
}

// ########## load/store instructions ##########

static uint32_t compile_parsed_str_ldr_instruction(
    parsed_str_ldr_instruction_t instruction,
    compiler_t* compiler
) {
    if (instruction.kind == PREINDEX || instruction.kind == POSTINDEX) {
        bool is_64_bit = true;
        if (instruction.kind == PREINDEX) {
            is_64_bit = 
                instruction.preindex_form.rt.is_64bit
                && instruction.preindex_form.xs.is_64bit;
        }
        else {
            is_64_bit = 
                instruction.postindex_form.rt.is_64bit
                && instruction.postindex_form.xs.is_64bit;
        }
        uint32_t bin = 0b1 << 31;                         // 1 for sdt
        bin          = bin | (uint32_t)(is_64_bit << 30); // set sf
        bin = bin | (uint32_t)(0b1110000 << 23); // U = 0 (signed offset)
        bool is_ldr   = instruction.opcode == LDR;
        bin           = bin | (uint32_t)(is_ldr << 22);

        bool is_pre   = (instruction.kind == PREINDEX);
        uint9_t simm9 = 0;
        if (is_pre) {
            simm9 = (int)instruction.preindex_form.imm.is_signed
                        ? instruction.preindex_form.imm.signed_val
                        : instruction.preindex_form.imm.unsigned_val;
        } else {
            simm9 = (int)instruction.postindex_form.imm.is_signed
                        ? instruction.postindex_form.imm.signed_val
                        : instruction.postindex_form.imm.unsigned_val;
        }
        uint12_t offset = simm9 << 2;
        offset          = offset | (uint12_t)(is_pre << 1);
        offset          = offset | 0b1;
        bin             = bin | ((uint32_t)offset << 10);

        uint32_t xn     = 0;
        if (is_pre) {
            xn = instruction.preindex_form.xs.reg_idx;
        } else {
            xn = instruction.postindex_form.xs.reg_idx;
        }
        bin         = bin | (xn << 5);

        uint32_t rt = 0;
        if (is_pre) {
            rt = instruction.preindex_form.rt.reg_idx;
        } else {
            rt = instruction.postindex_form.rt.reg_idx;
        }
        bin = bin | rt;
        return bin;
    }
    if (instruction.kind == REG_WITH_UNSIGNED_OFFSET) {
        bool is_64_bit = 
            instruction.unsigned_offset_form.rt.is_64bit
            && instruction.unsigned_offset_form.xs.is_64bit;
        uint32_t bin = 0b1 << 31;                         // 1 for sdt
        bin          = bin | (uint32_t)(is_64_bit << 30); // set sf
        bin = bin | (uint32_t)(0b1110010 << 23); // U = 1 (unsigned offset)
        bool is_ldr    = instruction.opcode == LDR;
        bin            = bin | (uint32_t)(is_ldr << 22);
        uint12_t imm12 = 0;
        if (instruction.unsigned_offset_form.has_offset) {
            imm12 = instruction.unsigned_offset_form.imm.unsigned_val;
        }
        bin         = bin | ((uint32_t)imm12 << 10);
        uint32_t xn = instruction.unsigned_offset_form.xs.reg_idx;
        bin         = bin | (xn << 5);
        bin         = bin | instruction.unsigned_offset_form.rt.reg_idx;
        return bin;
    }
    if (instruction.kind == REG_OFFSET) {
        bool is_64_bit = 
            instruction.reg_form.rt.is_64bit
            && instruction.reg_form.xm.is_64bit
            && instruction.reg_form.xs.is_64bit;
        uint32_t bin = 0b1 << 31;                         // 1 for sdt
        bin          = bin | (uint32_t)(is_64_bit << 30); // set sf
        bin = bin | (uint32_t)(0b1110010 << 23); // U = 1 (unsigned offset)
        bool is_ldr     = instruction.opcode == LDR;
        bin             = bin | (uint32_t)(is_ldr << 22);
        uint12_t offset = 0b1 << 11;
        uint12_t xm     = instruction.reg_form.xm.reg_idx;
        offset          = offset | (xm << 6);
        offset          = offset | 0b011010;
        bin             = bin | ((uint32_t)offset << 10);
        uint32_t xn     = instruction.reg_form.xs.reg_idx;
        bin             = bin | (xn << 5);
        bin             = bin | instruction.reg_form.rt.reg_idx;
        return bin;
    }
    if (instruction.kind == LABEL_FORM) {
        printf("kaka");
        known_label_t* label = map_find(
            compiler->known_labels, instruction.identifier_form.identifier.name
        );
        int32_t byte_offset = 0;
        if (label) {
            byte_offset =
                ((int32_t)label->idx - ((int32_t)compiler->output.len * 4)) / 4;
            // AURELIA: please put this byte offset into the instruction somehow
            // probably needs to be divided by 4
        } else {
            needs_linking_t* todo = malloc(sizeof(needs_linking_t));

            todo->name = strdup(instruction.identifier_form.identifier.name);
            todo->instruction_idx = compiler->output.len;
            // AURELIA: please fill out these bottom two idk what to put here
            todo->bit_offs = 5;
            todo->bit_len  = 19;
            // I think this should be 4
            todo->divisor = 4;
            array_t* arr  = map_find(
                compiler->needs_linking,
                instruction.identifier_form.identifier.name
            );
            if (!arr) {
                arr  = malloc(sizeof(array_t));
                *arr = new_array();
                map_insert(&(compiler->needs_linking), todo->name, arr);
            }
            array_append(arr, todo);
        }
        bool is_64_bit = instruction.identifier_form.rt.is_64bit;
        uint32_t bin    = 0; // 0 for load literal
        bin             = bin | (uint32_t)(is_64_bit << 30); // set sf
        bin             = bin | (0b011000 << 24);
        uint19_t simm19 = byte_offset; // this one needs doing
        bin             = bin | ((uint32_t)simm19 << 5);
        bin             = bin | instruction.identifier_form.rt.reg_idx;
        return bin;
    }
}

// ########## general compile_instruction ##########

uint32_t
compile_instruction(compiler_t* compiler, parsed_instruction_t instruction) {
    // WARN: We don't need to put `break` statements in the case clauses, since
    // we just immedately return the result of the compilation. However, if we
    // were to not immediately return in the clause, we would need `break`,
    // since otherwise the code would fall through to trying to evaluate next
    // case.
    switch (instruction.opcode) {
        case ADD:
        case ADDS:
        case SUB:
        case SUBS:
            return compile_parsed_add_family_instruction(
                instruction.add_family_instruction
            );

        case CMP:
        case CMN:
        case NEG:
        case NEGS:
            return compile_parsed_cmp_neg_family_instruction(
                instruction.cmp_neg_family_instruction
            );

        case AND:
        case ANDS:
        case BIC:
        case BICS:
        case EOR:
        case ORR:
        case EON:
        case ORN:
            return compile_parsed_and_family_instruction(
                instruction.and_family_instruction
            );

        case TST:
            return compile_parsed_tst_family_instruction(
                instruction.tst_family_instruction
            );

        case MOVK:
        case MOVN:
        case MOVZ:
            return compile_parsed_movk_family_instruction(
                instruction.movk_family_instruction
            );

        case MOV:
        case MVN:
            return compile_parsed_mov_movn_instruction(
                instruction.mov_movn_instruction
            );

        case MADD:
        case MSUB:
            return compile_parsed_madd_msub_instruction(
                instruction.madd_msub_instruction
            );

        case MUL:
        case MNEG:
            return compile_parsed_mul_mneg_instruction(
                instruction.mul_mneg_instruction
            );

        case B:
        case BEQ:
        case BNE:
        case BGE:
        case BLT:
        case BGT:
        case BLE:
        case BAL:
            return compile_parsed_b_family_instruction(
                instruction.b_family_instruction, compiler
            );

        case BR:
            return compile_parsed_br_instruction(instruction.br_instruction);

        case STR:
        case LDR:
            return compile_parsed_str_ldr_instruction(
                instruction.str_ldr_instruction, compiler
            );

        // These are to cover `IMMEDIATE`, `RAWINT`, etc.
        // NOTE: These should never be hit, since the parser should only
        // give
        /// instructions here, and not directives or other tokens.
        default: {
            PANIC("fell off switch");
        }
    }
}
