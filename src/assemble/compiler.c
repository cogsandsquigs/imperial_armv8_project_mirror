#include "assemble/compiler.h"
#include "assemble/compile_directive.h"
#include "assemble/compile_instruction.h"
#include "assemble/mmap_file.h"
#include "assemble/parsed_content.h"
#include "assemble/parser.h"
#include "common/array.h"
#include "common/errors.h"
#include "common/map.h"
#include <stdint.h>
#include <stdlib.h>

compiler_t new_compiler(FILE* input, int fd_output) {
    compiler_t result;
    if (new_asm_output(fd_output, &(result.output)) != 0) {
        PANIC("");
    }
    result.parser = new_parser(input);
    new_map(nullptr, &(result.known_labels));
    new_map(nullptr, &(result.needs_linking));

    return result;
}

int compile(compiler_t* compiler) {
    int result = 0;
    parsed_line_t line;

    result = parse_line(&(compiler->parser), &line);
    if (result != 0) {
        return result;
    }

    switch (line.kind) {
        case PARSED_INSTRUCTION: {
            append_instruction(
                &(compiler->output),
                compile_instruction(compiler, line.instruction)
            );
            return 0;
        }
        case PARSED_LABEL: {
            known_label_t* label =
                (known_label_t*)malloc(sizeof(known_label_t));
            label->idx = compiler->output.len * 4;
            map_insert(&(compiler->known_labels), line.label.name, label);
            // go back through the old bits
            array_t* needs_linking =
                map_find((compiler->needs_linking), line.label.name);
            if (needs_linking) {
                for (size_t i = 0; i < needs_linking->length; i++) {
                    needs_linking_t* todo = needs_linking->data[i];
                    uint32_t value        = ((int32_t)label->idx -
                                      ((int32_t)todo->instruction_idx * 4)) /
                                     (int32_t)todo->divisor;
                    value &= (1U << todo->bit_len) - 1;
                    value = value << todo->bit_offs;
                    compiler->output.output[todo->instruction_idx] &=
                        ~(((1U << todo->bit_len) - 1) << todo->bit_offs);
                    compiler->output.output[todo->instruction_idx] |= value;
                }
            }
            return 0;
        }
        case PARSED_DIRECTIVE: {
            if (compile_directive(compiler, &(line.directive)) != 0) {
                return 1;
            }
            return 0;
        }
        default: {
            PANIC("fell off switch");
        }
    }

    return 1;
}
