#include "common/instructions.h"
#include "emulate/cpu.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

// NOLINTBEGIN: cppcoreguidelines-avoid-magic-numbers

void cpu_load_literal() {
    cpu_t cpu = {};
    // poke an interesting number into memory
    *(uint64_t*)(cpu.mem) = 0xDEADC0DEF0CACC1A;
    // try load into a register
    data_transfer_load_literal_instruction_t instruction = {
        ._padding1 = 0b01100,
        ._padding2 = 0b0,
        .is_64_bit = 0,
        .rt        = 0,
        .simm19    = -16,
    };
    // start executing at 64 (16 bytes up)
    cpu.pc          = 64;
    cpu.int_regs[0] = 0;
    perform_data_transfer_op(&cpu, (data_transfer_instruction_t*)&instruction);

    // We should only have the lower bits

    TEST_ASSERT_EQUAL(0xF0CACC1A, cpu.int_regs[0]);
}

void cpu_unsigned_offset() {
    cpu_t cpu = {.pc = 0};
    // set base
    cpu.int_regs[0] = 0x300;
    // poke an interesting number into x1
    cpu.int_regs[1] = 0xDEADC0DEF0CACC1A;
    // put x1 into memory
    data_transfer_sdt_instruction_t instruction = {
        .rt                 = 1,
        .xn                 = 0,
        .offset             = 0xBEE / 8,
        .is_load            = 0,
        ._padding1          = 0,
        .is_unsigned_offset = 1,
        ._padding2          = 0b11100,
        .is_64_bit          = 1,
        ._padding3          = 0b1,
    };
    perform_data_transfer_op(&cpu, (data_transfer_instruction_t*)&instruction);
    TEST_ASSERT_EQUAL(0xDEADC0DEF0CACC1A, *(uint64_t*)(cpu.mem + 0xEEE));
    // make it now load into x2
    instruction.is_load   = 1;
    instruction.rt        = 2;
    instruction.is_64_bit = 0;
    instruction.offset    = 0xBEE / 4;
    perform_data_transfer_op(&cpu, (data_transfer_instruction_t*)&instruction);
    TEST_ASSERT_EQUAL(0xF0CACC1A, cpu.int_regs[2]);
}

// NOLINTEND

int main() {
    UNITY_BEGIN();

    RUN_TEST(cpu_load_literal);
    RUN_TEST(cpu_unsigned_offset);

    UNITY_END();
}
