/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005DD000(s32, s32);
extern void func_L00_005EB1D8(void *);
extern void func_L01_0043BB38(void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A37B8(void *, s32, s32, s32, s32);
extern u8 *D_00222BF4[];

/* Initializes a beam link: enables its path entry, spawns one part moby of class 0x1A7B for each
   segment, stores its position and enters state 1. */
void func_L01_0043B938(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *entry;
    s32 *point_count;
    s32 i;
    u8 *part;

    entry = D_00222BF4[0] + (*(s32 *)(vars + 0x64) << 5);
    *(u8 **)(vars + 0x6C) = entry;
    *(s32 *)(entry + 0x18) = 1;
    point_count = *(s32 **)(*(u8 **)(vars + 0x6C) + 0x10);
    for (i = 0; i < *point_count - 1; i++) {
        part = func_L00_005DD000(0x1A7B, 0);
        if (part != 0) {
            part[0x31] = 1;
            *(u16 *)(part + 0x32) = 0x40;
            part[0x30] = 0;
            *(u16 *)(part + 0x34) |= 0x104;
            func_L00_005EB1D8(part);
        }
        ((u8 **)(vars + 0x7C))[i] = part;
    }
    *(s32 *)(vars + 0x78) = 0;
    *(s32 *)(vars + 0x70) = 0;
    *(s32 *)(vars + 0x74) = 0;
    *(u128 *)(vars + 0xA0) = *(u128 *)(moby + 0x10);
    func_L01_005A37B8(moby, 6, 1, 1, 0);
    func_L01_0043BB38(moby);
    func_L01_00591BD8(moby, 1, -1);
}
