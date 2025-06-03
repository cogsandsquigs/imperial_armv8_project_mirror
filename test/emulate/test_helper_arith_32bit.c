#include "common/magic_numbers.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include "unity.h"
#include "unity_internals.h"

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void can_add_noflags() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = 5;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_ADD, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(9, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_add_noflags_overflow() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = UINT32_MAX - 3;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_ADD, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(0, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_add_flags() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = 5;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_ADDS, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(9, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_add_flags_overflow() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = UINT32_MAX - 3;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_ADDS, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(0, cpu.int_regs[0]);
    TEST_ASSERT_TRUE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_TRUE(cpu.pstate.v_flag);
    TEST_ASSERT_TRUE(cpu.pstate.c_flag);
}

void can_sub_noflags() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = 3;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_SUB, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(1, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_sub_noflags_overflow() {
    cpu_t cpu    = {};
    uint64_t lhs = 0;
    uint64_t rhs = 1;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_SUB, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(UINT32_MAX, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_sub_flags() {
    cpu_t cpu    = {};
    uint64_t lhs = 4;
    uint64_t rhs = 3;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_SUBS, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(1, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_FALSE(cpu.pstate.n_flag);
    TEST_ASSERT_FALSE(cpu.pstate.v_flag);
    TEST_ASSERT_FALSE(cpu.pstate.c_flag);
}

void can_sub_flags_overflow() {
    cpu_t cpu    = {};
    uint64_t lhs = 0;
    uint64_t rhs = 1;
    uint5_t reg  = 0;

    do_arithmetic(&cpu, ARITH_OPC_SUBS, reg, lhs, rhs, false);

    TEST_ASSERT_EQUAL(UINT32_MAX, cpu.int_regs[0]);
    TEST_ASSERT_FALSE(cpu.pstate.z_flag);
    TEST_ASSERT_TRUE(cpu.pstate.n_flag);
    TEST_ASSERT_TRUE(cpu.pstate.v_flag);
    TEST_ASSERT_TRUE(cpu.pstate.c_flag);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(can_add_noflags);
    RUN_TEST(can_add_noflags_overflow);
    RUN_TEST(can_add_flags);
    RUN_TEST(can_add_flags_overflow);
    RUN_TEST(can_sub_noflags);
    RUN_TEST(can_sub_noflags_overflow);
    RUN_TEST(can_sub_flags);
    RUN_TEST(can_sub_flags_overflow);
    return UNITY_END();
}
