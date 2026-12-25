#include "common.h"

extern s32 D_00328950[16];
/* 16 bytes in retail; declared with 8 so its lui/addiu stay adjacent (docs/agents/levers.md). */
extern u8 D_00221F20[8];
s32 D_00220978 = 0;
s32 D_0022097C = 0;

/* Copies up to 16 values from src into D_00328950 (the rest -1), clears the 16 flags in
 * D_00221F20, and records the count and arg2. */
void func_004F4E00(s32 count, s32 *src, s32 arg2)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        if (i < count) {
            D_00328950[i] = src[i];
        } else {
            D_00328950[i] = -1;
        }
        D_00221F20[i] = 0;
    }
    D_0022097C = arg2;
    D_00220978 = count;
}
