#include "assemble/compiler.h"
#include "assemble/mmap_file.h"
#include "assemble/parsed_content.h"
#include "common/errors.h"
int compile_directive(compiler_t* compiler, parsed_directive_t* directive) {
    switch (directive->directive) {
        case DIR_INT:
            append_instruction(
                &(compiler->output),
                (int)directive->int_directive.is_signed
                    ? (uint32_t)directive->int_directive.signed_val
                    : directive->int_directive.unsigned_val
            );
            break;
        default: {
            PANIC("fell off switch");
        }
    }

    return 0;
}
