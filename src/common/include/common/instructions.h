#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <common/bitints.h>
#include <stdint.h>

/******************************************
 * DATA PROCESSING INSTRUCTION, IMMEDIATE *
 ******************************************/

/// The interpretation of `opc` is as follows:
/// - 00: add, rd := rn + imm12
/// - 01: adds, rd := rn + imm12 and set flags
/// - 10: sub, rd := rn - imm12
/// - 11: subs, rd := rn - imm12 and set flags
typedef enum arith_opc {
    arith_opc_add = 0b00,
    arith_opc_adds = 0b01,
    arith_opc_sub = 0b10,
    arith_opc_subs = 0b11,
} __attribute__((packed)) arith_opc_t;

/// An arithmetic instruction, immediate.
///
/// NOTE: The interpretation of `opc` is detailed in the
/// arith_opc_t enum.
///
/// NOTE: When PSTATE is updated, they are done so like this:
/// - N is set to the sign bit of the result.
/// - Z is set only when the result is all zero.
/// - C: In an addition, C is set when the addition produced a carry
/// (unsigned
///     overflow), or zero otherwise. In a subtraction, C is set to zero if
///     the subtraction produced a borrow, otherwise it is set to one.
/// - V is set when there is signed overflow/underflow.
/// The rules for N, C and V depend on the bit-width of the instruction
typedef struct dp_imm_arith {
    /// The register that's the left-hand side of the operation.
    uint64_t rn : 5;

    /// The immediate number/data to on the right-hand side of the operation.
    /// This is a 12-bit number.
    uint64_t imm12 : 12;

    /// Whether or not to left-shift the operand by 12 bits. 1 if shift, 0 if
    /// not.
    uint64_t sh : 1;

} __attribute__((packed)) dp_imm_arith_t;

/// A wide-move instruction, immediate.
///
/// NOTE: The actual value of the data is `imm16 << (hw * 16)`.
///
/// NOTE: The interpretation of `opc` is as follows:
/// - 00: movn, rd := ~op (move wide with logical not)
/// - 10: movz, rd := op (move wide with zero)
/// - 11: movk, rd[shift + 15:shift] := imm16 (move wide with keep, where shift
///     = hw * 16)
typedef struct dp_imm_wmove {

    /// The immediate number/data to move into/out of a register.
    uint64_t imm16 : 16;

    /// The "left-shift" multiplier, i.e. how many multiples of 16 bits to
    /// left-shift by.
    uint64_t hw : 2;

} __attribute__((packed)) dp_imm_wmove_t;

/// The operation type a dp_imm_instruction_t performs.
/// 0b010 is arithmetic (see dp_imm_arith_t), and 0b101 is wide-move (see
/// dp_imm_wmove_t).
typedef enum dp_imm_opi {
    imm_opi_arithmetic = 0b010,
    imm_opi_widemove = 0b101,
} __attribute__((packed)) dp_imm_opi_t;

/// A data processing instruction, immediate.
///
/// NOTE: bitpacked fields are little-endian from top to bottom, so first bit in
/// first field is LSB.
typedef struct dp_imm_instruction {
    /// Destination register. If 0b11111, then it encodes for `ZR` (zero
    /// register/value), *unless* the instruction sets flags. If it sets flags,
    /// then it encodes for `SP` (stack pointer register).
    ///
    /// In the project spec, "You do not need to handle the case when rd is the
    /// stack pointer". However, it is useful to know this beforehand.
    uint64_t rd : 5;

    /// Operand. Union between arithmetic and wide-move instructions.
    ///
    /// NOTE: To interpret what kind of operation is performed on it (and thus
    /// whether its `dp_imm_arith_t` or `dp_imm_wmove_t`), see `opi`.
    uint64_t operand : 18;

    /// The operation type to perform. Detailed in dp_imm_opi_t.
    uint64_t opi : 3;

    /// Padding, always is 0b100
    uint64_t _padding : 3;

    /// Opcode
    uint64_t opc : 2;

    /// Size flag. 0 means we use 32-bit registers, i.e. `Wd`. 1 means we use
    /// 64-bit registers, i.e. `Xd`.
    bool is_64_bit : 1;

} __attribute__((packed)) dp_imm_instruction_t;

/*****************************************
 * DATA PROCESSING INSTRUCTION, REGISTER *
 *****************************************/

/// A data-processing (register-based) operand for arithmetic/logic.
typedef struct dp_reg_al {
    uint64_t shift : 6;
} __attribute__((packed)) dp_reg_al_t;

/// A data-processing (register-based) operand for multiplication.
typedef struct dp_reg_mul {
    uint64_t ra : 5;
    uint64_t x  : 1;
} __attribute__((packed)) dp_reg_mul_t;

/// A data processing instruction, register.
///
/// NOTE: bitpacked fields are little-endian from top to bottom, so first bit in
/// first field is LSB.
typedef struct dp_reg_instruction {
    /// Destination register. If 0b11111, it encodes for `ZR` (zero register).
    uint64_t rd : 5;

    /// Register that has the left-hand side value of the operation.
    uint64_t rn : 5;

    /// Operand value.
    uint64_t operand : 6;

    /// Register that has the right-hand side value of the operation.
    ///
    /// NOTE: If there is a shift specified, it is performed on this register.
    uint64_t rm : 5;

    /// Whether or not the shifter should be bitwise negated (logical only).
    uint64_t n : 1;

    /// The shift to do on the operand. Specifically:
    /// - 00: LSL (Logical Shift Left)
    /// - 01: LSR (Logical Shift Right)
    /// - 10: ASR (Arithmetic Shift Right)
    /// - 11: ROR (Rotate Right)
    uint64_t shift : 2;

    /// Whether or not the operation is arithmetic. 1 if arithmetic, 0 if
    /// logical.
    uint64_t is_arith : 1;

    /// Padding, always is 0b101
    uint64_t _padding : 3;

    /// Whether or not the operation is multiplication.
    uint64_t m : 1;

    /// Opcode type.
    uint64_t opc : 2;

    /// Size flag. 0 means we use 32-bit registers, i.e. `Wd`. 1 means we use
    /// 64-bit registers, i.e. `Xd`.
    bool is_64_bit : 1;
} __attribute__((packed)) dp_reg_instruction_t;

/************************************
 * SINGLE DATA TRANSFER INSTRUCTION *
 ************************************/

/// Pre/post index offsetting.
typedef struct sdt_pre_post_index_offset {
    uint64_t _padding1  : 1;
    bool is_pre_indexed : 1;
    uint64_t simm9      : 9;
    uint64_t _padding2  : 1;
} __attribute__((packed)) sdt_pre_post_index_offset_t;

/// Register index offsetting.
typedef struct sdt_register_offset {
    uint64_t _padding1 : 6;
    uint64_t xm        : 5;
    uint64_t _padding2 : 1;
} __attribute__((packed)) sdt_register_offset_t;

/// The playload for a single data transfer (SDT) instruction.
typedef struct data_transfer_sdt_instruction {
    /// The target register. If 0b11111, it encodes for `SP` (stack pointer).
    ///
    /// NOTE: According to project spec, this is optional.
    uint64_t rt : 5;

    /// The register we read the address from (plus something else depending on
    /// the instruction).
    uint64_t xn : 5;

    /// Offset value. This is interpreted as a 12-bit memory offset from the PC
    /// when `is_unsigned_offset` is true. Otherwise, it's interpreted as either
    /// `sdt_pre_post_index_offset_t` or `sdt_register_offset_t` depending on
    /// the high bit
    uint64_t offset : 12;

    /// Load flag. When 1/true, it's a load. When 0/false, it's a store.
    bool is_load : 1;

    /// Padding. Always 0b0.
    uint64_t _padding1 : 1;

    /// Whether or not we are in *unsigned offset* addressing mode.
    bool is_unsigned_offset : 1;

    /// Padding, always 0b11100
    uint64_t _padding2 : 5;

    /// The size flag. 0 means we use 32-bit registers, i.e. `Wd`. 1 means we
    /// use 64-bit registers, i.e. `Xd`.
    bool is_64_bit : 1;

    /// Always  0b1.
    bool _padding3 : 1;

} __attribute__((packed)) data_transfer_sdt_instruction_t;

/// A data transfer instruction, which is either a load or a store, and is
/// either a single data transfer or a load literal operation.
typedef struct data_transfer_load_literal_instruction_t {
    /// The target register. If 0b11111, it encodes for `SP` (stack pointer).
    ///
    /// NOTE: According to project spec, this is optional.
    uint64_t rt : 5;

    /// The address (/4) of where we load the data from.
    uint64_t simm19 : 19;

    /// Padding, always 0b01100
    uint64_t _padding1 : 6;

    /// The size flag. 0 means we use 32-bit registers, i.e. `Wd`. 1 means we
    /// use 64-bit registers, i.e. `Xd`.
    bool is_64_bit : 1;

    /// Padding, always 0b0
    bool _padding2 : 1;

} __attribute__((packed)) data_transfer_load_literal_instruction_t;

/// A general data transfer instruction, a union of both types of data transfer.
typedef union data_transfer_instruction {
    /// A single data transfer instruction.
    data_transfer_sdt_instruction_t sdt;

    /// A load literal instruction.
    data_transfer_load_literal_instruction_t load_literal;

    /// Used for differentiating between the two types of data transfer
    struct {
        /// The target register.
        uint64_t rt : 5;

        /// Padding
        uint64_t _padding : 26;

        /// 1 if single data transfer, 0 if load literal
        bool is_sdt : 1;
    } __attribute__((packed)) distinguish;
} data_transfer_instruction_t;

/********************
 * BRANCH INSTRUCTION *
 ********************/

/// An unconditional branch instruction, immediate.
typedef struct branch_unconditional_imm {
    /// The immediate value to branch to, in 26 bits.
    BITFIELD_SIGNED(imm26, 26);

    /// Padding, always 0b000101
    BITFIELD_UNSIGNED(_padding1, 6);

} __attribute__((packed)) branch_unconditional_imm_t;

/// An unconditional branch instruction, register.
typedef struct branch_unconditional_reg {
    /// Padding, always 0b00000
    BITFIELD_UNSIGNED(_padding1, 5);

    /// The register we store the branching value to.
    BITFIELD_UNSIGNED(xn, 5);

    /// Padding, always 0b1101011000011111000000
    BITFIELD_UNSIGNED(_padding2, 22);
} __attribute__((packed)) branch_unconditional_reg_t;

/// A conditional branch instruction, immediate.
typedef struct branch_conditional_imm {

    /// The condition code to branch on.
    BITFIELD_UNSIGNED(cond, 4);

    /// Padding
    BITFIELD_UNSIGNED(_padding1, 1);

    /// The immediate value to branch to, in 19 bits.
    BITFIELD_UNSIGNED(imm19, 19);

    /// Padding, always 0b01010100
    BITFIELD_UNSIGNED(_padding2, 8);

} __attribute__((packed)) branch_conditional_imm_t;

/// A jump/branch instruction.
typedef union branch_instruction {
    /// Immediate branching.
    branch_unconditional_imm_t imm;

    /// Register-based branching.
    branch_unconditional_reg_t reg;

    /// Conditional (immediate) branching.
    branch_conditional_imm_t cond;

    struct {
        // Padding.
        BITFIELD_UNSIGNED(_padding, 30);

        // Distinguinging bits.
        // If:
        //  - 0b00: Unconditional branch (immediate)
        //  - 0b11: Unconditional Register branch
        //  - 0b01: Conditional branch (immediate)
        uint2_t op0 : 2;
    } __attribute__((packed)) distinguish;
} __attribute__((packed)) branch_instruction_t;

/***************************
 * GENERALIZED INSTRUCTION *
 ***************************/

/// The instruction type. Just a union between the different kinds of
/// instructions.
typedef union instruction {

    /// Data processing instruction, immediate.
    dp_imm_instruction_t dp_imm;

    /// Data processing instruction, register.
    dp_reg_instruction_t dp_reg;

    /// Load/store instruction
    data_transfer_instruction_t data_transfer;

    /// Jump instruction.
    branch_instruction_t jump;

    /// A "fake" instruction that is used to distinguish between the different
    /// kinds
    /// of instructions. See `op0` for the different kinds of instructions.
    struct distinguishing_instruction {
        /// Padding.
        uint25_t _padding_1 : 25;

        /// The distinguishing opcode. To tell the types of instructions, we use
        /// this table:
        /// - 0b100x: Data Processing (Immediate)
        /// - 0bx101: Data Processing (Register)
        /// - 0bx1x0: Loads and Stores
        /// - 0b101x: Branches
        uint4_t op0 : 4;

        /// Padding.
        uint3_t _padding_2 : 3;

    } distinguish;
} __attribute__((packed)) instruction_t;

/// Determines if we are a data processing instruction, immediate.
inline bool is_dp_imm_instruction(const instruction_t* instruction);

/// Determines if we are a data processing instruction, register.
inline bool is_dp_reg_instruction(const instruction_t* instruction);

/// Determines if we are a load/store instruction.
inline bool is_load_store_instruction(const instruction_t* instruction);

/// Determines if we are a branch instruction.
inline bool is_branch_instruction(const instruction_t* instruction);

#endif // !INSTRUCTIONS_H
