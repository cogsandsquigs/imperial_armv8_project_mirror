#ifndef MAGIC_NUMBERS_H
#define MAGIC_NUMBERS_H

/**************
 * ARITHMETIC *
 **************/

/// The interpretation of `opc` is as follows:
typedef enum arith_opc {
    ARITH_OPC_ADD  = 0b00, /// - 00: add, rd := rn + imm12
    ARITH_OPC_ADDS = 0b01, /// - 01: adds, rd := rn + imm12 and set flags
    ARITH_OPC_SUB  = 0b10, /// - 10: sub, rd := rn - imm12
    ARITH_OPC_SUBS = 0b11, /// - 11: subs, rd := rn - imm12 and set flags
} arith_opc_t;

/************
 * SHIFTING *
 ************/

/// The shift to do on the operand.
typedef enum shift_type {
    SHIFT_TYPE_LSL = 0b00, // Logical Shift Left
    SHIFT_TYPE_LSR = 0b01, // Logical Shift Right
    SHIFT_TYPE_ASR = 0b10, // Arithmetic Shift Right
    SHIFT_TYPE_ROR = 0b11, // Rotate Right
} shift_type_t;

/***********************
 * BRANCH INSTRUCTIONS *
 ***********************/

typedef enum branch_condition {
    BRANCH_CONDITION_EQ = 0b0000, // Equal
    BRANCH_CONDITION_NE = 0b0001, // Not equal
    BRANCH_CONDITION_GE = 0b1010, // Signed greater than or equal
    BRANCH_CONDITION_LT = 0b1011, // Signed less than
    BRANCH_CONDITION_GT = 0b1100, // Signed greater than
    BRANCH_CONDITION_LE = 0b1101, // Signed less than or equal
    BRANCH_CONDITION_AL = 0b1110, // Always (unconditional)
} branch_condition_t;

#endif // !MAGIC_NUMBERS_H
