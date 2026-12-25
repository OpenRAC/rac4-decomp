/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern char D_002220B0[8];
extern vu0_q D_0022C650[4];

// Stores arg1 as a word at D_002220B0, then copies 4 quadwords from src to D_0022C650, setting each w to 1.0.
void func_L00_00597918(vu0_q *src, s32 arg1)
{
    s32 i;

    *(s32 *)D_002220B0 = arg1;
    for (i = 0; i < 4; i++) {
        vu0_q v = src[i];
        D_0022C650[i] = v;
        __asm__("vmove.w %0, $vf0" : "=j"(v) : "0"(v)); /* w = 1.0 */
        D_0022C650[i] = v;
    }
}
