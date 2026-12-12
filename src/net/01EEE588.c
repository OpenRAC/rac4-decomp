/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011AB04(u8 *);
extern void func_01F0C090(char *arg0, s32 arg1);

extern s32 D_0019C400[];

void func_01EEE588(u8 *arg0, u8 *arg1) {
    s8 *base = (s8 *)arg0;
    s32 len = 0x40;
    s32 v = *(s32 *)arg1;
    s32 a;

    *(s32 *)(base + 0x2C) = v;
    if (v == 1) {
        len = 0x14;
    } else {
        func_01F0C090((char *)D_0019C400, 0x106);
    }
    func_0011A370((u8 *)(base + 0x30), arg1 + 4, len);
    a = len + (s32)base;
    a = *(s8 *)(a + 0x30);
    if (a != 0) {
        func_01F0C090((char *)D_0019C400, 0x10C);
    }
    if ((u32)func_0011AB04((u8 *)(base + 0x30)) >= 0x41) {
        func_01F0C090((char *)D_0019C400, 0x10D);
    }
    *(s32 *)(base + 0x74) = *(s32 *)(arg1 + 0x48);
}
