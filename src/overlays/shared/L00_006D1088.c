/* cflags: -mno-split-addresses */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/L00_006D4A90.c, with the US names. */
#include "common.h"

extern s32 D_0021DDB4[];

void func_L00_006D1088(void *arg0, void *arg1) {
    if ((u8) (*(u8 *)((s8 *)(arg1) + (0x54))) < 3U) {

        (*(s8 *)((s8 *)(arg1) + (0x31))) = 0;
        (*(u16 *)((s8 *)(arg1) + (0x34))) = (u16) ((*(u16 *)((s8 *)(arg1) + (0x34))) | 1);
        return;
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x2EE8))) != 0) {

        (*(s8 *)((s8 *)(arg1) + (0x31))) = 0;
        (*(u16 *)((s8 *)(arg1) + (0x34))) = (u16) ((*(u16 *)((s8 *)(arg1) + (0x34))) | 1);
        return;
    }
    if (D_0021DDB4[0] != 2) {
        (*(s8 *)((s8 *)(arg1) + (0x31))) = 1;
        (*(u16 *)((s8 *)(arg1) + (0x34))) = (u16) ((*(u16 *)((s8 *)(arg1) + (0x34))) & 0xFFFE);
        return;
    }
    (*(s8 *)((s8 *)(arg1) + (0x31))) = 0;
    (*(u16 *)((s8 *)(arg1) + (0x34))) = (u16) ((*(u16 *)((s8 *)(arg1) + (0x34))) | 1);
}
