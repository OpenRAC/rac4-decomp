#include "common.h"

extern u8 D_307254[];

/* Sets the selected row of a context's list. */
void func_004A01F0(s32 context, s32 row) {
    s32 *p = (s32 *)(D_307254 + (context << 9));
    p[11] = row;
}
