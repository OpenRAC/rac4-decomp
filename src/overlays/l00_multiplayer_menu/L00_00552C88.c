/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* runs a table of packed 64-bit commands through a handler table, with an optional per-step callback */
s32 func_L00_00552C88(u8 *a0, s32 a1) {
    u64 *tab;
    s32 flag;
    s32 res;
    u32 op;
    u64 e;
    s32 idx;

    res = 0;
    *(s32 *)(a0 + 0x20) = 0;
    flag = *(s64 *)(a0 + 0xE0) & 2;
    tab = *(u64 **)(a0 + 0x1C);
    if (flag) {
        if (*(s32 *)(a0 + 0xC8) == 0) flag = 0;
    }
    *(s32 *)(a0 + 0xCC) = a1;
    for (;;) {
        if (*(s32 *)(a0 + 0x20) > *(s32 *)(a0 + 0x18)) return 9;
        if (flag) {
            res = ((s32 (*)(u8 *, s32, u8 *, u32, s64, s64))*(s32 *)(a0 + 0xC8))(a0, *(s32 *)(a0 + 0xCC), a0 + 0x48, 0xFFFFFFFF, 0, 0);
            if (res != 0) break;
        }
        idx = *(s32 *)(a0 + 0x20);
        e = tab[idx];
        *(s32 *)(a0 + 0x20) = idx + 1;
        if (e == 0) return res;
        op = e & 0xFF;
        res = ((s32 (*)(u8 *, s32, s32, s32, s32))(*(s32 **)a0)[op >> 4])(a0, op & 0xF, (e >> 8) & 0xFF, (e >> 16) & 0xFF, (e >> 24) & 0xFF);
        if (res != 0) break;
        if (op == 1) break;
    }
    return res;
}
