#include "common/instructions.h"
#include "emulate/cpu.h"
#include "unity.h"
#include "unity_internals.h"

void setUp() {}
void tearDown() {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void test_arith_add() {
    cpu_t cpu = {};
    cpu.int_regs[2] = 0xF2EE;
    dp_imm_instruction_t instruction = {
        .rd = 3,
        .operand = 0x0FEA2,
        .opi = 0b010,
        ._padding = 0b100,
        .opc = 0b00,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0x102D88, cpu.int_regs[3]);
}

void test_widemove_z() {
    cpu_t cpu = {};
    dp_imm_instruction_t instruction = {
        .rd = 3,
        .operand = 0x2C001,
        .opi = 0b101,
        ._padding = 0b100,
        .opc = 0b10,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xC00100000000, cpu.int_regs[3]);
}

void test_widemove_n() {
    cpu_t cpu = {};
    dp_imm_instruction_t instruction = {
        .rd = 3,
        .operand = 0x2C001,
        .opi = 0b101,
        ._padding = 0b100,
        .opc = 0b00,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xffff3ffeffffffff, cpu.int_regs[3]);
}

void test_widemove_k() {
    cpu_t cpu = {};
    cpu.int_regs[3] = 0x133713371337;
    dp_imm_instruction_t instruction = {
        .rd = 3,
        .operand = 0x1C001,
        .opi = 0b101,
        ._padding = 0b100,
        .opc = 0b11,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0x1337C0011337, cpu.int_regs[3]);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_widemove_z);
    RUN_TEST(test_widemove_n);
    RUN_TEST(test_widemove_k);

    return UNITY_END();
}
