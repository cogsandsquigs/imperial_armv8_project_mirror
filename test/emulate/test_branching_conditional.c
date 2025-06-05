#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/cpu.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void test_branch_if_eq() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};

    // Branch to 7 instructions out
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_EQ, // EQ (Equal)
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction1);

    TEST_ASSERT_EQUAL(7 * 4, cpu.pc);

    // Branch 3 instructions backwards
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_EQ, // EQ (Equal)
        ._padding1 = 0b0,
        .imm19     = -3,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction2);

    TEST_ASSERT_EQUAL(4 * 4, cpu.pc);
}

void test_branch_if_ne() {
    // Should branch if not equal
    // Branch 3 instructions backwards
    cpu_t cpu1                            = {.pc = 0, .pstate = {.z_flag = 0}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_NE, // NE (Not Equal)
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);

    // Shouldn't branch if equal
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu2                            = {.pc = 0, .pstate = {.z_flag = 1}};
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_NE, // NE (Not Equal)
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu2, (branch_instruction_t*)&instruction2);
    TEST_ASSERT_EQUAL(0, cpu2.pc);
}

void test_branch_if_ge() {
    // Should branch if signed greater than or equal
    cpu_t cpu1 = {.pc = 0, .pstate = {.n_flag = 1, .v_flag = 1}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_GE,
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);

    // Shouldn't branch if not greater than or equal
    cpu_t cpu2                            = {.pc = 0, .pstate = {.n_flag = 1}};
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_GE,
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu2, (branch_instruction_t*)&instruction2);
    TEST_ASSERT_EQUAL(0, cpu2.pc);
}

void test_branch_if_lt() {
    // Should branch if signed less than
    cpu_t cpu1 = {.pc = 0, .pstate = {.n_flag = 0, .v_flag = 1}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_LT,
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);

    // Shouldn't branch if not less than
    cpu_t cpu2 = {.pc = 0, .pstate = {.n_flag = 1, .v_flag = 1}};
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_LT,
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu2, (branch_instruction_t*)&instruction2);
    TEST_ASSERT_EQUAL(0, cpu2.pc);
}

void test_branch_if_gt() {
    // Should branch if greater than
    cpu_t cpu1 = {.pc = 0, .pstate = {.z_flag = 0, .n_flag = 1, .v_flag = 1}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_GT,
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);

    // Shouldn't branch if not greater than
    cpu_t cpu2 = {.pc = 0, .pstate = {.z_flag = 1, .n_flag = 0, .v_flag = 1}};
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_GT,
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu2, (branch_instruction_t*)&instruction2);
    TEST_ASSERT_EQUAL(0, cpu2.pc);
}

void test_branch_if_le() {
    // Should branch if signed less than or equal
    cpu_t cpu1 = {.pc = 0, .pstate = {.z_flag = 1, .n_flag = 0, .v_flag = 1}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_LE,
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);

    // Shouldn't branch if not signed less than or equal
    cpu_t cpu2 = {.pc = 0, .pstate = {.z_flag = 0, .n_flag = 1, .v_flag = 1}};
    branch_conditional_imm_t instruction2 = {
        .cond      = BRANCH_CONDITION_LE,
        ._padding1 = 0b0,
        .imm19     = 7,
        ._padding2 = 0b01010100,
    };

    perform_branch_op(&cpu2, (branch_instruction_t*)&instruction2);
    TEST_ASSERT_EQUAL(0, cpu2.pc);
}

void test_branch_if_al() {
    // Should branch if signed less than or equal
    cpu_t cpu1 = {.pc = 0, .pstate = {.z_flag = 1, .n_flag = 0, .v_flag = 1}};
    branch_conditional_imm_t instruction1 = {
        .cond      = BRANCH_CONDITION_AL,
        ._padding1 = 0b0,
        .imm19     = 13,
        ._padding2 = 0b01010100,
    };
    perform_branch_op(&cpu1, (branch_instruction_t*)&instruction1);
    TEST_ASSERT_EQUAL(13 * 4, cpu1.pc);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_branch_if_eq);
    RUN_TEST(test_branch_if_ne);
    RUN_TEST(test_branch_if_ge);
    RUN_TEST(test_branch_if_lt);
    RUN_TEST(test_branch_if_gt);
    RUN_TEST(test_branch_if_le);
    RUN_TEST(test_branch_if_al);

    return UNITY_END();
}
