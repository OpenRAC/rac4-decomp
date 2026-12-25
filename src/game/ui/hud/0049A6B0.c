#include "common.h"

extern u8 D_306D20[];

/* Clears the given bits from a context's shown and hidden overlay masks. */
void func_0049A6B0(s32 context, s32 bits) {
    s32 *e = (s32 *)(D_306D20 + context * 16);
    s32 mask = ~bits;
    e[2] = e[2] & mask;
    e[3] = e[3] & mask;
}
