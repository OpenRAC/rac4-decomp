/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_003F92E0(u32, s32 *, s32 *, s32 *);
extern void func_00405DA0(u32, u32, u32, u32, s32, s32);
extern void func_003F9398(u32, u32, u32, u32, s32, s32);
extern void func_00126E20(s32);

// Marks the header word 0x14 below the block, reads three sizes for the entry, runs one of two relocators on it and flushes both caches.
void func_003F9208(u32 a0, u32 a1, u32 a2, u32 a3) {
    s32 x;
    s32 y;
    s32 z;
    u32 d = a1 ^ a2;
    u32 n = a3 >> 1;
    s32 odd = a3 & 1;
    u32 *p;

    if (!odd) {
        p = (u32 *)(a0 - 0x14);
    } else {
        p = (u32 *)(a0 - d - 0x14);
    }

    if (!odd) {
        *p = (u32)p;
        func_003F92E0(n, &x, &y, &z);
        func_00405DA0(a0, a0 + d, a0 - x, a2, y, z);
    } else {
        *p = 0;
        func_003F92E0(n, &x, &y, &z);
        func_003F9398(a0 - d, a0, a0 - d - x, a2, y, z);
    }
    func_00126E20(0);
    func_00126E20(2);
}
