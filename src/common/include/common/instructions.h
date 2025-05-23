#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include <stdint.h>

/******************************************
 * DATA PROCESSING INSTRUCTION, IMMEDIATE *
 ******************************************/

/// An arithmetic instruction, immediate.
///
/// NOTE: The interpretation of `opc` is as follows:
/// - 00: add, rd := rn + imm12
/// - 01: adds, rd := rn + imm12 and set flags
/// - 10: sub, rd := rn - imm12
/// - 11: subs, rd := rn - imm12 and set flags
///
/// NOTE: When PSTATE is updated, they are done so like this:
/// - N is set to the sign bit of the result.
/// - Z is set only when the result is all zero.
/// - C: In an addition, C is set when the addition produced a carry (unsigned
///     overflow), or zero otherwise. In a subtraction, C is set to zero if the
///     subtraction produced a borrow, otherwise it is set to one.
/// - V is set when there is signed overflow/underflow.
/// The rules for N, C and V depend on the bit-width of the instruction
typedef struct dp_imm_arith {
    /// The register that's the left-hand side of the operation.
    int rn : 5;

    /// The immediate number/data to on the right-hand side of the operation.
    /// This is a 12-bit number.
    int imm12 : 12;

    /// Whether or not to left-shift the operand by 12 bits. 1 if shift, 0 if
    /// not.
    int sh : 1;

} dp_imm_arith_t;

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
    int imm16 : 16;

    /// The "left-shift" multiplier, i.e. how many multiples of 16 bits to
    /// left-shift by.
    int hw : 2;

} dp_imm_wmove_t;

/// Union of the two types of immediate operands.
typedef union dp_imm_operand {
    dp_imm_arith_t arith;
    dp_imm_wmove_t wmove;
} dp_imm_operand_t;

/// A data processing instruction, immediate.
///
/// NOTE: bitpacked fields are little-endian from top to bottom, so first bit in
/// first field is LSB.
typedef struct dp_imm_instruction {
    /// Destination register. If 0b11111, then it encodes for `SP` (stack
    /// pointer), *unless* the instruction sets flags. If it sets flags, then it
    /// encodes for `ZR` (zero register).
    ///
    /// In the project spec, "You do not need to handle the case when rd is the
    /// stack pointer". However, it is useful to know this beforehand.
    int rd : 5;

    /// Operand. Union between arithmetic and wide-move instructions.
    ///
    /// NOTE: This should *always* be interpreted as `dp_imm_operand_t`.
    ///
    /// WARN: DO NOT PROCESS THIS AS ANYTHING OTHER THAN `dp_imm_operand_t`!
    int operand : 18;

    /// The operation type to perform. 0b010 is arithmetic (see dp_imm_arith_t),
    /// and 0b101 is wide-move (see dp_imm_wmove_t).
    int opi : 3;

    /// Padding, always is 0b100
    int _padding : 3;

    /// Opcode
    int opc : 2;

    /// Size flag
    int sf : 1;

} __attribute__((packed)) dp_instruction_t;

/*****************************************
 * DATA PROCESSING INSTRUCTION, REGISTER *
 *****************************************/

#endif // !INSTRUCTIONS_H
