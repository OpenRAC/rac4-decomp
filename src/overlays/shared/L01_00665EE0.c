/* cflags: -O2 -G8 -fno-strength-reduce */
#include "common.h"

extern s32 D_0021E824;
extern u32 D_L01_002480C0[];

// Clears the first table slot that holds the supplied value.
void func_L01_00665EE0(u32 value)
{
    s32 i;

    if (D_0021E824 != 1) {
        return;
    }
    i = 0;
    if (D_L01_002480C0[0] == value) {
        D_L01_002480C0[0] = 0;
        return;
    }
next:
    {
        u32 *table;
        u32 *slot;

        if (++i >= 256) {
            return;
        }
        table = D_L01_002480C0;
        slot = table + i;
        if (*slot == value) {
            *slot = 0;
            return;
        }
    }
    goto next;
}
