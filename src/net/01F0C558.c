/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EF072C();
extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019E918[];

/* Append a block of bytes to a bounded buffer, checking its bounds. */
void func_01F0C558(u8 *a0, s32 a1, s32 a2, u8 *a3, s32 a4) {
    if (*(s32 *)(a0 + 8) == 0) {
        func_01F0C090((char *)D_0019E918, 0xAD);
    }
    func_01EF072C(*(s32 *)(a0 + 0x18));
    if (a3 != (u8 *)(*(s32 *)(a0 + 8) + *(s32 *)(a0 + 0x14))) {
        if (*(s32 *)(a0 + 0x14) != 0) {
            func_01F0C090((char *)D_0019E918, 0xC2);
        }
        func_0011A370((u8 *)(*(s32 *)(a0 + 8) + *(s32 *)(a0 + 0x14)), a3, a4);
    }
    *(s32 *)(a0 + 0x14) = *(s32 *)(a0 + 0x14) + a4;
    if ((u32)*(s32 *)(a0 + 0xC) < (u32)*(s32 *)(a0 + 0x14)) {
        func_01F0C090((char *)D_0019E918, 0xC6);
    }
    func_01EF072C(*(s32 *)(a0 + 0x18));
}
