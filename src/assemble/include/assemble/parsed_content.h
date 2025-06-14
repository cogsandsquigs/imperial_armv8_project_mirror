#ifndef ASSEMBLE_PARSED_CONTENT_H
#define ASSEMBLE_PARSED_CONTENT_H

#include "assemble/location.h"
#include "assemble/tokens.h"
#include "common/instructions.h"
#include <stddef.h>
#include <stdint.h>

typedef struct parsed_register {
    bool is_64bit;
    int reg_idx;
    location_t location;
} parsed_register_t;

typedef parsed_register_t parsed_payload_xn_t;

typedef struct parsed_immediate {
    bool is_signed;
    union {
        uint64_t unsigned_val;
        int64_t signed_val;
    };
    location_t location;
} parsed_immediate_t;

typedef struct parsed_payload_signed_immediate {
    int64_t value;
    location_t location;
} parsed_payload_signed_immediate_t;

typedef struct parsed_literal {
    int64_t value;
    location_t location;
} parsed_literal_t;

typedef struct parsed_identifier {
    char* name;
    location_t location;
} parsed_identifier_t;

typedef location_t parsed_comma_t;
typedef location_t parsed_newline_t;
typedef location_t parsed_bracket_open_t;
typedef location_t parsed_bracket_close_t;
typedef location_t parsed_hashtag_t;
typedef location_t parsed_exclamation_t;
typedef location_t parsed_dot_t;

typedef struct parsed_shift {
    shift_t shift_type;
    int64_t distance;
    location_t location;
} parsed_shift_t;

// <Rd|SP>, <Rn|SP>, #<imm>{, lsl #(0|12)}
typedef struct rs_rs_imm_opt_shift {
    parsed_register_t rd;
    parsed_register_t rn;
    parsed_immediate_t imm;
    bool has_shift;
    parsed_shift_t shift;
} rs_rs_imm_opt_shift_t;

// <Rd>, <Rn>, <Rm>{, <shift> #<imm>}
typedef struct reg_reg_reg_opt_shift {
    parsed_register_t rd;
    parsed_register_t rn;
    parsed_register_t rm;
    bool has_shift;
    parsed_shift_t shift;
} reg_reg_reg_opt_shift_t;

// <Rn|SP>, #<imm>{, lsl #(0|12)}
typedef struct rs_imm_opt_shift {
    parsed_register_t rn;
    parsed_immediate_t imm;
    bool has_shift;
    parsed_shift_t shift;
} rs_imm_opt_shift_t;

// <Rn>, <Rm>{, <shift> #<imm>}
typedef struct reg_reg_opt_shift {
    parsed_register_t rn;
    parsed_register_t rm;
    bool has_shift;
    parsed_shift_t shift;
} reg_reg_opt_shift_t;

typedef struct reg_reg_reg_reg {
    parsed_register_t rd;
    parsed_register_t rn;
    parsed_register_t rm;
    parsed_register_t ra;
} reg_reg_reg_reg_t;

// <Rt>, [<Xn|SP>, #<simm>]! (pre-index)
typedef struct reg_xs_simm_preindex {
    parsed_register_t rt;
    parsed_register_t xs;
    parsed_payload_signed_immediate_t simm;
    bool is_post_index;
} reg_xs_simm_preindex_t;

// <Rt>, [<Xn|SP>], #<simm> (post-index)
typedef reg_xs_simm_preindex_t reg_xs_simm_postindex_t;

// <Rt>, [<Xn|SP>{, #<imm>}]
typedef struct reg_xs_opt_offset {
    parsed_register_t rt;
    parsed_register_t xs;
    bool has_offset;
    parsed_immediate_t imm;
} reg_xs_opt_offset_t;

// <Rt>, [<Xn|SP>, <Xm>]
typedef struct reg_xs_xreg {
    parsed_register_t rt;
    parsed_register_t xs;
    parsed_register_t xm;
} reg_xs_xreg_t;

// <Rt>, <literal>
typedef struct reg_literal {
    parsed_register_t rt;
    parsed_literal_t literal;
} reg_literal_t;

typedef struct parsed_add_family_instruction {
    token_type_t opcode;
    bool is_immediate_form;
    union {
        rs_rs_imm_opt_shift_t imm_form;
        reg_reg_reg_opt_shift_t reg_form;
    };
} parsed_add_family_instruction_t;

typedef struct parsed_madd_msub_instruction {
    token_type_t opcode;
    reg_reg_reg_reg_t payload;
} parsed_madd_msub_instruction_t;

typedef struct parsed_mul_mneg_instruction {
    token_type_t opcode;
    reg_reg_reg_opt_shift_t payload;
} parsed_mul_mneg_instruction_t;

typedef struct parsed_and_family_instruction {
    token_type_t opcode;
    reg_reg_reg_opt_shift_t payload;
} parsed_and_family_instruction_t;

typedef struct parsed_cmp_neg_family_instruction {
    token_type_t opcode;
    bool is_immediate_form;
    union {
        rs_imm_opt_shift_t imm_form;
        reg_reg_opt_shift_t reg_form;
    };
} parsed_cmp_neg_family_instruction_t;

typedef struct parsed_tst_family_instruction {
    reg_reg_opt_shift_t payload;
} parsed_tst_family_instruction_t;

typedef struct parsed_movk_family_instruction {
    token_type_t opcode;
    rs_imm_opt_shift_t payload;
} parsed_movk_family_instruction_t;

typedef struct parsed_mov_movn_instruction {
    token_type_t opcode;
    reg_reg_opt_shift_t payload;
} parsed_mov_movn_instruction_t;

// add the rest of the instruction variants here

typedef struct parsed_b_family_instruction {
    token_type_t opcode;
    parsed_literal_t literal;
} parsed_b_family_instruction_t;

typedef struct parsed_br_instruction {
    parsed_register_t reg;
} parsed_br_instruction_t;

typedef struct parsed_str_ldr_instruction {
    token_type_t opcode;
    enum {
        PREINDEX,
        POSTINDEX,
        REG_WITH_UNSIGNED_OFFSET,
        REG_OFFSET,
        LITERAL_FORM
    } kind;
    union {
        reg_xs_simm_preindex_t preindex_form;
        reg_xs_simm_postindex_t postindex_form;
        reg_xs_opt_offset_t unsigned_offset_form;
        reg_xs_xreg_t reg_form;
        reg_literal_t literal_form; // literal form is only for ldr!!
    };
} parsed_str_ldr_instruction_t;

typedef struct parsed_instruction {
    token_type_t opcode;
    bool is_64_bit;
    union {
        parsed_add_family_instruction_t add_family_instruction;
        parsed_cmp_neg_family_instruction_t cmp_neg_family_instruction;
        parsed_and_family_instruction_t and_family_instruction;
        parsed_tst_family_instruction_t tst_family_instruction;
        parsed_b_family_instruction_t b_family_instruction;
        parsed_br_instruction_t br_instruction;
        parsed_str_ldr_instruction_t str_ldr_instruction;
        parsed_movk_family_instruction_t movk_family_instruction;
        parsed_mov_movn_instruction_t mov_movn_instruction;
        parsed_madd_msub_instruction_t madd_msub_instruction;
        parsed_mul_mneg_instruction_t mul_mneg_instruction;
    };
    location_t location;
} parsed_instruction_t;

typedef union parsed_payload {
    reg_reg_reg_reg_t reg_reg_reg_reg;
    rs_rs_imm_opt_shift_t rs_rs_imm_opt_shift;
    reg_reg_reg_opt_shift_t reg_reg_reg_opt_shift;
    rs_imm_opt_shift_t rs_imm_opt_shift;
    reg_reg_opt_shift_t reg_reg_opt_shift;
    parsed_literal_t literal;
    parsed_register_t reg;
    reg_xs_simm_preindex_t addr_reg_xs_simm_preindex;
    reg_xs_simm_postindex_t addr_reg_xs_simm_postindex;
    reg_xs_opt_offset_t addr_reg_xs_opt_offset;
    reg_xs_xreg_t addr_reg_xs_xreg;
    reg_literal_t addr_reg_literal;
    parsed_payload_signed_immediate_t simm;
} parsed_payload_t;

// ****************
// *  DIRECTIVES  *
// ****************

typedef struct parsed_int_directive {
    bool is_signed;
    union {
        int32_t signed_val;
        uint32_t unsigned_val;
    };
} parsed_int_directive_t;

typedef enum directive {
    DIR_INT,
} directive_t;

typedef struct parsed_directive {
    directive_t directive;
    union {
        parsed_int_directive_t int_directive;
    };
} parsed_directive_t;

// *************
// *  ELEMENT  *
// *************

typedef enum parsed_line_kind {
    PARSED_INSTRUCTION,
    PARSED_LABEL,
    PARSED_DIRECTIVE
} parsed_line_kind_t;

typedef struct parsed_line {
    parsed_line_kind_t kind;
    union {
        parsed_instruction_t instruction;
        parsed_identifier_t label;
        parsed_directive_t directive;
    };
} parsed_line_t;

typedef struct parsed_file_element parsed_file_element_t;

typedef struct parsed_file_element {
    parsed_line_t* line;
    parsed_file_element_t* next;
} parsed_file_element_t;

typedef struct parsed_file {
    parsed_file_element_t* head;
    parsed_file_element_t* tail;
} parsed_file_t;

// Also includes everything from token_t but i cba to write them all out
typedef enum parsed_element_kind {
    // parsed_shift_t
    PARSED_SHIFT = TOKEN_TYPE_MAX,
    // generic form over x0/r0
    PARSED_REGISTER,
    // parsed_identifier_t
    PARSED_IDENTIFIER,
    // parsed_immediate_t
    PARSED_IMMEDIATE,
    // parsed_signed_immediate_t
    PARSED_SIGNED_IMMEDIATE,
    // parsed_literal_t
    PARSED_LITERAL,
    // parsed_comma_t
    PARSED_COMMA,
    // parsed_bracket_open_t
    PARSED_BRACKET_OPEN,
    // parsed_bracket_close_t
    PARSED_BRACKET_CLOSE,
    // parsed_hashtag_t
    PARSED_HASHTAG,
    // parsed_exclamation_t
    PARSED_EXCLAMATION,
    // parsed_newline_t
    PARSED_NEWLINE,
    PARSED_DOT,

    // various payloads
    PARSED_PAYLOAD_reg_reg_reg_reg,
    PARSED_PAYLOAD_reg_reg_reg_opt_shift,
    PARSED_PAYLOAD_rs_rs_imm_opt_shift,
    PARSED_PAYLOAD_reg_reg_opt_shift,
    PARSED_PAYLOAD_rs_imm_opt_shift,
    PARSED_PAYLOAD_literal_t,
    PARSED_PAYLOAD_xn_t,
    PARSED_PAYLOAD_reg_xs_simm_preindex,
    PARSED_PAYLOAD_reg_xs_simm_postindex,
    PARSED_PAYLOAD_reg_xs_opt_shift_unsigned_offset,
    PARSED_PAYLOAD_reg_xs_xm_register_offset,
    PARSED_PAYLOAD_reg_literal_ldr,
    PARSED_PAYLOAD_signed_immediate_t,

    PARSED_ELEMENT_INSTRUCTION,
    PARSED_ELEMENT_DIRECTIVE,
    PARSED_ELEMENT_LABEL,

    PARSED_LINE,
    PARSED_FILE,
} parsed_element_kind_t;

typedef struct parsed_element {
    parsed_element_kind_t kind;
    union {
        token_t token;
        parsed_shift_t shift;
        parsed_register_t reg;
        parsed_identifier_t identifier;
        parsed_immediate_t imm;
        parsed_payload_signed_immediate_t simm;
        parsed_literal_t literal;
        parsed_line_t* line;
        parsed_file_t* file;
        parsed_payload_t payload;
        parsed_newline_t newline;
        parsed_comma_t comma;
        parsed_bracket_open_t bracket_open;
        parsed_bracket_close_t bracket_close;
        parsed_hashtag_t hashtag;
        parsed_exclamation_t exclamation;
        parsed_instruction_t instruction;
        parsed_directive_t directive;
        parsed_identifier_t label;
        parsed_dot_t dot;
    };
} parsed_element_t;

#endif // !ASSEMBLE_PARSED_CONTENT_H
