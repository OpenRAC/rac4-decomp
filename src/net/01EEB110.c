/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern const char D_0019BA30[];

u8 *func_01EEB110(u8 *a0, u8 *a1) {
    u8 *p;

    if (func_0011AE00(a1, D_0019BA30, 7) != 0) {
        return 0;
    }
    a1 += 9;
    if (func_01EEE070((s8)*a1) == 0) {
        *(s32 *)(a0 + 0x869C) = 0x258;
        return 0;
    }
    *(s32 *)(a0 + 0x869C) = func_0011EB90(a1);
    p = (u8 *)func_0011A700(a1, 0xA);
    return p != 0 ? p + 1 : 0;
}
