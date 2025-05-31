#include "common/instructions.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void branch_immediate() {
    // Start at PC 0
    cpu_t cpu = {.pc = 0};

    // Branch to 7 instructions out
    branch_unconditional_imm_t instruction1 = {
        .imm26 = 7,
        ._padding1 = 0b000101,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction1);

    TEST_ASSERT_EQUAL(7 * 4, cpu.pc);

    // Branch 3 instructions backwards
    branch_unconditional_imm_t instruction2 = {
        .imm26 = -3,
        ._padding1 = 0b000101,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction2);

    TEST_ASSERT_EQUAL(4 * 4, cpu.pc);
}

void branch_register() {
    // Start at PC 0, register 2 at 3 and register 3 at 9
    cpu_t cpu = {.pc = 0, .int_regs = {0, 0, 3, 9}};

    branch_unconditional_reg_t instruction1 = {
        ._padding1 = 0b00000,
        .xn = 3, // Register 3
        ._padding2 = 0b1101011000011111000000,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction1);

    // Print bits of instruction1 (32 bit)
    printf("Instruction1: %08x\n", *(uint32_t*)&instruction1);

    TEST_ASSERT_EQUAL(9, cpu.pc);

    // Make sure that branching regester sets, and not adds.

    branch_unconditional_reg_t instruction2 = {
        ._padding1 = 0b00000,
        .xn = 2, // Register 3
        ._padding2 = 0b1101011000011111000000,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction2);

    TEST_ASSERT_EQUAL(3, cpu.pc);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(branch_immediate);
    RUN_TEST(branch_register);

    return UNITY_END();
}
