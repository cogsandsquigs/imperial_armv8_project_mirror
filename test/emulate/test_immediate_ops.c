#include "common/instructions.h"
#include "emulate/cpu.h"
#include "unity.h"
#include "unity_internals.h"

void setUp() {}
void tearDown() {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void test_arith_add() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 9;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b00,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(19, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_add_shift() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 0x3;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x22222, // sh = 1, imm12 = 273 = 0x111, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b00,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0x111003, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_add_32bits() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = UINT64_MAX - 15;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b00,
        .is_64_bit = false
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xFFFFFFFA, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_adds() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 9;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b01,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(19, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_adds_flags() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = UINT64_MAX - 9;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b01,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0, cpu.int_regs[3]);
    TEST_ASSERT_TRUE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_TRUE(cpu.pstate.v_flag);
    TEST_ASSERT_TRUE(cpu.pstate.c_flag);
}

void test_arith_adds_32bits_flags() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 0xFFFFFFF6;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10 = 0xA, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b01,
        .is_64_bit = false
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0, cpu.int_regs[3]);
    TEST_ASSERT_TRUE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_TRUE(cpu.pstate.v_flag);
    TEST_ASSERT_TRUE(cpu.pstate.c_flag);
}

void test_arith_sub() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 10;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x122, // imm12 = 9, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b10,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(1, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_sub_shift() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = UINT64_MAX;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x22222, // sh = 1, imm12 = 273 = 0x111, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b10,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xFFFFFFFFFFEEEFFF, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_sub_32bits() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = UINT64_MAX;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x122, // imm12 = 9, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b10,
        .is_64_bit = false
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xFFFFFFF6, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_subs() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 10;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x122, // imm12 = 9, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b11,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(1, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void test_arith_subs_flags() {
    cpu_t cpu                        = {};
    cpu.int_regs[2]                  = 9;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x142, // imm12 = 10, rn = 2
        .opi       = 0b010,
        ._padding  = 0b100,
        .opc       = 0b11,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(-1, cpu.int_regs[3]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_TRUE(cpu.pstate.n_flag);
    TEST_ASSERT_TRUE(cpu.pstate.v_flag);
    TEST_ASSERT_TRUE(cpu.pstate.c_flag);
}

void test_widemove_z() {
    cpu_t cpu                        = {};
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x2C001,
        .opi       = 0b101,
        ._padding  = 0b100,
        .opc       = 0b10,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xC00100000000, cpu.int_regs[3]);
}

void test_widemove_n() {
    cpu_t cpu                        = {};
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x2C001,
        .opi       = 0b101,
        ._padding  = 0b100,
        .opc       = 0b00,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0xffff3ffeffffffff, cpu.int_regs[3]);
}

void test_widemove_k() {
    cpu_t cpu                        = {};
    cpu.int_regs[3]                  = 0x133713371337;
    dp_imm_instruction_t instruction = {
        .rd        = 3,
        .operand   = 0x1C001,
        .opi       = 0b101,
        ._padding  = 0b100,
        .opc       = 0b11,
        .is_64_bit = true
    };
    perform_dp_immediate_op(&cpu, &instruction);

    TEST_ASSERT_EQUAL(0x1337C0011337, cpu.int_regs[3]);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_arith_add);
    RUN_TEST(test_arith_add_shift);
    RUN_TEST(test_arith_add_32bits);
    RUN_TEST(test_arith_adds);
    RUN_TEST(test_arith_adds_flags);
    RUN_TEST(test_arith_adds_32bits_flags);
    RUN_TEST(test_arith_sub);
    RUN_TEST(test_arith_sub_32bits);
    RUN_TEST(test_arith_sub_shift);
    RUN_TEST(test_arith_subs);
    RUN_TEST(test_arith_subs_flags);
    RUN_TEST(test_widemove_z);
    RUN_TEST(test_widemove_n);
    RUN_TEST(test_widemove_k);

    return UNITY_END();
}
