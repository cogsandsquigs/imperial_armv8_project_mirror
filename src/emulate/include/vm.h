#ifndef __EMULATE_VM_H__
#define __EMULATE_VM_H__

#include <stdint.h>

typedef struct vm {
    /// The integer registers for the CPU. As specified in the ARMv8-A spec, the
    /// whole register is referred to as `X<num>`, whereas the last 32 bits of
    /// the register are referred to as `W<num>`.
    ///
    /// NOTE: The X30 general-purpose register is used as the procedure call
    /// link register.
    ///
    /// WARN: When writing to the register, if we write to `W<num>`, the upper
    /// 32 bits are blanked to 0.
    ///
    /// NOLINTNEXTLINE: Yes it's a magic number, but overkill to specify var.
    uint64_t int_regs[31];

    /// The stack pointer for the CPU. This is `SP` in ARMv8-A.
    ///
    /// NOTE: Lower 32 bits can be referred to as WSP.
    uint64_t sp;

    /// The program counter for the CPU. This is `PC` in ARMv8-A.
    uint64_t pc;
} vm_t;

#endif //!___EMULATE_VM_H__
