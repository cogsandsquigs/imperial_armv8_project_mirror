#ifndef COMMON_UTILS_H
#define COMMON_UTILS_H

#define UNUSED(x) (void)(x)

#define max(x, y) (((x) > (y)) ? (x) : (y))

#define M_CHECK(...) M_CHECK_(__VA_ARGS__)
#define M_CHECK_(a, b, ...) b

#define M_IS_PAREN(x) M_CHECK(M_IS_PAREN_ x, 0)
#define M_IS_PAREN_(...) 1, 1

#define M_CONCAT(a, b) M_CONCAT_(a, b)
#define M_CONCAT_(a, b) a##b

#define BASE0(fn)
#define BASE1(fn, a) fn(a)
#define BASE2(fn, a, b) fn(a), fn(b)
#define BASE3(fn, a, b, c) fn(a), fn(b), fn(c)
#define BASE4(fn, a, b, c, d) fn(a), fn(b), fn(c), fn(d)
#define BASE5(fn, a, b, c, d, e) fn(a), fn(b), fn(c), fn(d), fn(e)
#define BASE6(fn, a, b, c, d, e, f) fn(a), fn(b), fn(c), fn(d), fn(e), fn(f)
#define BASE7(fn, a, b, c, d, e, f, g)                                         \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g)
#define BASE8(fn, a, b, c, d, e, f, g, h)                                      \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h)
#define BASE9(fn, a, b, c, d, e, f, g, h, i)                                   \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i)
#define BASE10(fn, a, b, c, d, e, f, g, h, i, j)                               \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j)
#define BASE11(fn, a, b, c, d, e, f, g, h, i, j, k)                            \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j), fn(k)
#define BASE12(fn, a, b, c, d, e, f, g, h, i, j, k, l)                         \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j),      \
        fn(k), fn(l)
#define BASE13(fn, a, b, c, d, e, f, g, h, i, j, k, l, m)                      \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j),      \
        fn(k), fn(l), fn(m)
#define BASE14(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n)                   \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j),      \
        fn(k), fn(l), fn(m), fn(n)
#define BASE15(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o)                \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j),      \
        fn(k), fn(l), fn(m), fn(n), fn(o)
#define BASE16(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p)             \
    fn(a), fn(b), fn(c), fn(d), fn(e), fn(f), fn(g), fn(h), fn(i), fn(j),      \
        fn(k), fn(l), fn(m), fn(n), fn(o), fn(p)

#define COUNT_(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, ...) q
#define COUNT16(...)                                                           \
    COUNT_(                                                                    \
        __VA_ARGS__, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0  \
    )
#define MAP16(f, ...) M_CONCAT(BASE, COUNT16(__VA_ARGS__))(f, __VA_ARGS__)

#define BASE0_SEMI(fn)
#define BASE1_SEMI(fn, a) fn(a)
#define BASE2_SEMI(fn, a, b)                                                   \
    fn(a);                                                                     \
    fn(b)
#define BASE3_SEMI(fn, a, b, c)                                                \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c)
#define BASE4_SEMI(fn, a, b, c, d)                                             \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d)
#define BASE5_SEMI(fn, a, b, c, d, e)                                          \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e)
#define BASE6_SEMI(fn, a, b, c, d, e, f)                                       \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f)
#define BASE7_SEMI(fn, a, b, c, d, e, f, g)                                    \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g)
#define BASE8_SEMI(fn, a, b, c, d, e, f, g, h)                                 \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h)
#define BASE9_SEMI(fn, a, b, c, d, e, f, g, h, i)                              \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i)
#define BASE10_SEMI(fn, a, b, c, d, e, f, g, h, i, j)                          \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j)
#define BASE11_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k)                       \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k)
#define BASE12_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k, l)                    \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k);                                                                     \
    fn(l)
#define BASE13_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k, l, m)                 \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k);                                                                     \
    fn(l);                                                                     \
    fn(m)
#define BASE14_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n)              \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k);                                                                     \
    fn(l);                                                                     \
    fn(m);                                                                     \
    fn(n)
#define BASE15_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o)           \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k);                                                                     \
    fn(l);                                                                     \
    fn(m);                                                                     \
    fn(n);                                                                     \
    fn(o)
#define BASE16_SEMI(fn, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p)        \
    fn(a);                                                                     \
    fn(b);                                                                     \
    fn(c);                                                                     \
    fn(d);                                                                     \
    fn(e);                                                                     \
    fn(f);                                                                     \
    fn(g);                                                                     \
    fn(h);                                                                     \
    fn(i);                                                                     \
    fn(j);                                                                     \
    fn(k);                                                                     \
    fn(l);                                                                     \
    fn(m);                                                                     \
    fn(n);                                                                     \
    fn(o);                                                                     \
    fn(p)

#define MAP16_SEMI(f, ...)                                                     \
    M_CONCAT(M_CONCAT(BASE, COint ipow(int base, int exp)
{
    int result = 1;
    for (;;) {
        if (exp & 1) result *= base;
        exp >>= 1;
        if (!exp) break;
        base *= base;
    }

    return result;
}UNT16(__VA_ARGS__)), _SEMI)(f, __VA_ARGS__)

#endif // !COMMON_UTILS_H
