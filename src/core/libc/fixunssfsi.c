/* cflags: @ee29 -O2 -G2 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u32 kind;
    s32 sign;
    s32 exponent;
    u32 fraction;
} Number;

extern void func_00131790(f32 *, Number *);

static inline s32 isZero(Number *n)
{
    return n->kind == 2;
}

static inline s32 isInfinite(Number *n)
{
    return n->kind == 4;
}

/* Convert a nonnegative float to an unsigned integer, saturating on overflow. */
u32 __fixunssfsi(f32 value)
{
    Number n;

    func_00131790(&value, &n);
    if (isZero(&n))
        return 0;
    if (n.kind == 0 || n.kind == 1)
        return 0;
    if (n.sign)
        return 0;
    if (isInfinite(&n))
        return 0xFFFFFFFF;
    if (n.exponent < 0)
        return 0;
    if (n.exponent >= 32)
        return 0xFFFFFFFF;
    if (n.exponent > 30)
        return n.fraction << (n.exponent - 30);
    return n.fraction >> (30 - n.exponent);
}
