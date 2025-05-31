#include "common/instructions.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void branch_unconditional() {
    branch_unconditional_imm_t instruction = {
        /// The immediate value to branch to, in 26 bits.
        .imm26 = 7,

        /// Padding, always 0b000101
        ._padding1 = 0b000101,
    };

    cpu_t cpu = {
        .pc = 0, // Start at PC 0
    };

    perform_branch_op(&cpu, (branch_instruction_t*)&instruction);

    TEST_ASSERT_EQUAL(7, cpu.pc);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(branch_unconditional);

    return UNITY_END();
}
