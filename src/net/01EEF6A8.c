/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
extern s32 D_0019C400[];
extern s32 func_0011AB04(void *);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EEE2DC(void);
extern void func_01F0C090(char *arg0, s32 arg1);

void func_01EEF6A8(u8 *arg0, u8 *arg1) {
    u8 *vt;
    u8 *vt2;
    u8 *vt3;
    u8 *t;
    s32 s0;
    void *tp;

    vt = *(u8 **)(arg1 + 0xB0);
    *(s32 *)(arg0 + 0x24) = 1;
    *(u8 **)(arg0 + 0x30C0) = arg1;
    vt = *(u8 **)(vt + 0x50);
    t = ((u8 *(*)(u8 *))(vt))(arg1);
    if (t == 0)
        func_01F0C090((char *)D_0019C400, 0x57E);
    vt2 = *(u8 **)(arg1 + 0xB0);
    vt2 = *(u8 **)(vt2 + 0x58);
    s0 = ((s32 (*)(u8 *))(vt2))(arg1);
    func_01EEDCD0(arg0 + 0xB8, t, func_0011AB04(t) + 1);
    vt3 = *(u8 **)(arg1 + 0xB0);
    vt3 = *(u8 **)(vt3 + 0x5C);
    *(void **)(arg0 + 0xB0) = ((void *(*)(u8 *))(vt3))(arg1);
    tp = ((void *(*)(u8 *))(*(u8 **)(*(u8 **)(arg1 + 0xB0) + 0x60)))(arg1);
    *(s32 *)(arg0 + 0x30BC) = s0;
    *(void **)(arg0 + 0xB4) = tp;
    *(s32 *)(arg0 + 0x30B8) = ((s32 (*)(u8 *))(*(u8 **)(*(u8 **)(arg1 + 0xB0) + 0x64)))(arg1);
    tp = func_01EEE2DC();
    ((void (*)(void *, u8 *))(*(u8 **)(*(u8 **)((u8 *)tp + 0xD8) + 0x34)))(tp, t);
}
