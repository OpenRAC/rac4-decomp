/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"

extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019D240[];

/* Checks the counters for overflow, sets the fill ratio and the two status flags. */
void func_01EFA064(u8 *a0) {
    s32 c;
    s32 n;
    s32 t;
    *(s32 *)(a0 + 0x160) = 0;
    if (*(s32 *)(a0 + 0xF0) + *(s32 *)(a0 + 0xFC) < *(s32 *)(a0 + 0xF0)) {
        func_01F0C090(D_0019D240, 0x275);
    }
    n = *(s32 *)(a0 + 0x100);
    t = *(s32 *)(a0 + 0xEC);
    if (n < t) {
        *(f32 *)(a0 + 0x160) = (f32)*(s32 *)(a0 + 0xF4) / (f32)t;
    }
    c = *(s32 *)(a0 + 0xF0);
    if (c == 0) {
        *(s32 *)(a0 + 0x11C) = 0;
    } else {
        *(s32 *)(a0 + 0x11C) = 1;
    }
    if (c + n < t + 1) {
        *(s32 *)(a0 + 0x120) = 1;
    } else {
        *(s32 *)(a0 + 0x120) = 0;
    }
}
