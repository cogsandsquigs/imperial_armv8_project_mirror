#include "common/instructions.h"
#include "common/magic_numbers.h"
#include "emulate/cpu.h"
#include "emulate/helpers.h"
#include "unity.h"

#include <stdbool.h>
#include <stdio.h>

void setUp(void) {}
void tearDown(void) {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void test_madd() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};
    set_register(&cpu, 0b00000, 0, true, false);
    set_register(&cpu, 0b00001, 2, true, false);
    set_register(&cpu, 0b00010, 3, true, false);
    set_register(&cpu, 0b00011, 2, true, false);
    dp_reg_instruction_t instruction1 = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000010,
        .rm        = 0b00011,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = true,
        ._padding  = 0b101,
        .m         = true,
        .opc       = 0b00,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction1);
    TEST_ASSERT_EQUAL(7, get_register(&cpu, 0, true));
}

void test_msub() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};
    set_register(&cpu, 0b00000, 0, true, false);
    set_register(&cpu, 0b00001, 2, true, false);
    set_register(&cpu, 0b00010, 3, true, false);
    set_register(&cpu, 0b00011, 2, true, false);
    dp_reg_instruction_t instruction1 = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b100010,
        .rm        = 0b00011,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = true,
        ._padding  = 0b101,
        .m         = true,
        .opc       = 0b00,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction1);
    TEST_ASSERT_EQUAL(-1, get_register(&cpu, 0, true));
}

void test_logic() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};
    set_register(&cpu, 0b00000, 0, true, false);
    set_register(&cpu, 0b00001, 0b110101, true, false);
    set_register(&cpu, 0b00010, 0b010110, true, false);
    dp_reg_instruction_t instruction_and = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b00,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_and);
    TEST_ASSERT_EQUAL(0b010100, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_orr = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_orr);
    TEST_ASSERT_EQUAL(0b110111, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_eor = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b10,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_eor);
    TEST_ASSERT_EQUAL(0b100011, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_ands = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b11,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_ands);
    TEST_ASSERT_EQUAL(0b010100, get_register(&cpu, 0, true));
    TEST_ASSERT_EQUAL(0, cpu.pstate.n_flag);
    TEST_ASSERT_EQUAL(0, cpu.pstate.z_flag);

    dp_reg_instruction_t instruction_bic = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = true,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b00,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_bic);
    TEST_ASSERT_EQUAL(0b100001, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_orn = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = true,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_orn);
    TEST_ASSERT_EQUAL(0b110101 | ~0b010110, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_eon = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = true,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b10,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_eon);
    TEST_ASSERT_EQUAL(0b110101 ^ ~0b010110, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_bics = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = true,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b11,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_bics);
    TEST_ASSERT_EQUAL(0b100001, get_register(&cpu, 0, true));
    TEST_ASSERT_EQUAL(0, cpu.pstate.n_flag);
    TEST_ASSERT_EQUAL(0, cpu.pstate.z_flag);
}

void test_arithmetic() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};
    set_register(&cpu, 0b00000, 0, true, false);
    set_register(&cpu, 0b00001, 2, true, false);
    set_register(&cpu, 0b00010, 3, true, false);
    dp_reg_instruction_t instruction1 = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 0b000000,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = true,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b00,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction1);
    TEST_ASSERT_EQUAL(5, get_register(&cpu, 0, true));
}

void test_shift() {
    // Start at PC 0, PSTATE: Z = 0
    cpu_t cpu = {.pc = 0, .pstate = {.z_flag = 1}};
    set_register(&cpu, 0b00000, 0, true, false);
    set_register(&cpu, 0b00001, 0, true, false);
    set_register(&cpu, 0b00010, 0x18593576abf9fd72, true, false);
    dp_reg_instruction_t instruction_lsl_32_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = false
    };

    perform_dp_register_op(&cpu, &instruction_lsl_32_bit);
    TEST_ASSERT_EQUAL(0xabf9fd72 << 2, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_lsr_32_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b01,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = false
    };

    perform_dp_register_op(&cpu, &instruction_lsr_32_bit);
    TEST_ASSERT_EQUAL(0xabf9fd72 >> 2, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_asr_32_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b10,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = false
    };

    perform_dp_register_op(&cpu, &instruction_asr_32_bit);
    TEST_ASSERT_EQUAL(0xeafe7f5c, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_ror_32_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b11,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = false
    };

    perform_dp_register_op(&cpu, &instruction_ror_32_bit);
    TEST_ASSERT_EQUAL(0xaafe7f5c, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_lsl_64_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b00,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_lsl_64_bit);
    TEST_ASSERT_EQUAL(0x18593576abf9fd72 << 2, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_lsr_64_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b01,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_lsr_64_bit);
    TEST_ASSERT_EQUAL(0x18593576abf9fd72 >> 2, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_asr_64_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b10,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_asr_64_bit);
    TEST_ASSERT_EQUAL(0x06164d5daafe7f5c, get_register(&cpu, 0, true));

    dp_reg_instruction_t instruction_ror_64_bit = {
        .rd        = 0b00000,
        .rn        = 0b00001,
        .operand   = 2,
        .rm        = 0b00010,
        .n         = false,
        .shift     = 0b11,
        .is_arith  = false,
        ._padding  = 0b101,
        .m         = false,
        .opc       = 0b01,
        .is_64_bit = true
    };

    perform_dp_register_op(&cpu, &instruction_ror_64_bit);
    TEST_ASSERT_EQUAL(0x86164d5daafe7f5c, get_register(&cpu, 0, true));
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(test_madd);
    RUN_TEST(test_msub);
    RUN_TEST(test_logic);
    RUN_TEST(test_arithmetic);
    RUN_TEST(test_shift);

    return UNITY_END();
}