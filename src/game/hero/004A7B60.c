#include "common.h"

extern s32 func_004908D0();
extern u8 D_003D7D88[];

/* Returns whether one of the buttons returned by func_004908D0 for action 0x10 is set in the
   hero's pad, using the word at 0x1A4 when pressed is set and at 0x1A0 otherwise. */
s32 func_004A7B60(u8 *hero, s32 pressed) {
    s32 mask;
    s32 t;

    if (*(s32 *)(hero + 0x2EE0) != 0)
        return 0;
    mask = func_004908D0(0x10, *(s32 *)(hero + 0x2F10));
    if (mask & 0x10) {
        t = *(s32 *)(D_003D7D88 + *(s32 *)(hero + 0x2F10) * 0x1C);
        if (t != 0 && t != 0x12)
            mask &= ~0x10;
    }
    t = *(s32 *)(hero + 0x2F00);
    return ((pressed != 0 ? ((s32 *)t)[0x1A4 / 4] : ((s32 *)t)[0x1A0 / 4]) & mask) != 0;
}
