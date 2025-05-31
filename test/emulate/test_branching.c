#include "common/instructions.h"
#include "emulate/cpu.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void branch_unconditional() {
    // Start at PC 0
    cpu_t cpu = {.pc = 0};

    // Branch to 7 bits out
    branch_unconditional_imm_t instruction1 = {
        .imm26 = 7,
        ._padding1 = 0b000101,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction1);

    TEST_ASSERT_EQUAL(7, cpu.pc);

    // Branch 3 bits backwards
    branch_unconditional_imm_t instruction2 = {
        .imm26 = -3,
        ._padding1 = 0b000101,
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction2);

    TEST_ASSERT_EQUAL(4, cpu.pc);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(branch_unconditional);

    return UNITY_END();
}
