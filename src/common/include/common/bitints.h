#ifndef COMMON_BITINTS_H
#define COMMON_BITINTS_H

#include <stdint.h>

/// Macro to define bit integers.
#define DEFINE_BITINT_TYPE(bit_size)                                           \
    typedef _BitInt(bit_size) int##bit_size##_t;                               \
    typedef unsigned _BitInt(bit_size) uint##bit_size##_t;

/// Macro to nicely define bitpacked-struct fields for unsigned integers.
#define BITFIELD_UNSIGNED(name, bit_size) uint##bit_size##_t name : bit_size

/// Macro to nicely define bitpacked-struct fields for signed integers.
#define BITFIELD_SIGNED(name, bit_size) int##bit_size##_t name : bit_size

typedef unsigned _BitInt(1) uint1_t;

DEFINE_BITINT_TYPE(2);
DEFINE_BITINT_TYPE(3);
DEFINE_BITINT_TYPE(4);
DEFINE_BITINT_TYPE(5);
DEFINE_BITINT_TYPE(6);
DEFINE_BITINT_TYPE(7);
// DEFINE_BITINT_TYPE(8); // Already defined in stdint.h
DEFINE_BITINT_TYPE(9);
DEFINE_BITINT_TYPE(10);
DEFINE_BITINT_TYPE(11);
DEFINE_BITINT_TYPE(12);
DEFINE_BITINT_TYPE(13);
DEFINE_BITINT_TYPE(14);
DEFINE_BITINT_TYPE(15);
// DEFINE_BITINT_TYPE(16); // Already defined in stdint.h
DEFINE_BITINT_TYPE(17);
DEFINE_BITINT_TYPE(18);
DEFINE_BITINT_TYPE(19);
DEFINE_BITINT_TYPE(20);
DEFINE_BITINT_TYPE(21);
DEFINE_BITINT_TYPE(22);
DEFINE_BITINT_TYPE(23);
DEFINE_BITINT_TYPE(24);
DEFINE_BITINT_TYPE(25);
DEFINE_BITINT_TYPE(26);
DEFINE_BITINT_TYPE(27);
DEFINE_BITINT_TYPE(28);
DEFINE_BITINT_TYPE(29);
DEFINE_BITINT_TYPE(30);

#endif // !COMMON_BITINTS_H
