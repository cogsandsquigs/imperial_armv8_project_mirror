#ifndef ASSEMBLE_COMPILE_DIRECTIVE_H
#define ASSEMBLE_COMPILE_DIRECTIVE_H

#include "assemble/compiler.h"
#include "assemble/parsed_content.h"
int compile_directive(compiler_t* compiler, parsed_directive_t* directive);

#endif // !ASSEMBLE_COMPILE_DIRECTIVE_H
