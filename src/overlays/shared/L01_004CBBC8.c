#include "common.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0066CCE8(void *, s32);
extern u8 *D_00222D14;
extern u8 *D_0021DFF0;

/* Run the callbacks of the two slot words of the linked block, then flag the entries of its other slot words. */
void func_L01_004CBBC8(u8 *arg0) {
    s32 i;
    u8 *s1;

    s1 = *(u8 **)(arg0 + 0xAC);
    for (i = 0; i < 2; i++) {
        s32 v;
        u8 *s0;
        void *p;
        u8 *q;

        if (i == 0) {
            v = *(s32 *)(s1 + 0x2B8);
        } else {
            v = *(s32 *)(s1 + 0x2F8);
        }
        if (v == -1) {
            continue;
        }
        s0 = D_00222D14 + (v << 8);
        p = func_L00_005DEBD0(*(s16 *)(s0 + 0xBC), 7, 0xC);
        if (p == 0) {
            continue;
        }
        q = D_0021DFF0;
        if ((*(s8 *)(q + 9) == 0 || *(s8 *)(q + 0xA) != 0) && q[0xD] != 0) {
            continue;
        }
        ((void (*)(void *))*(s32 *)((u8 *)p + 8))(s0);
        if (D_0021DFF0[0xD] != 0) {
            continue;
        }
        *(s32 *)(s0 + 0x98) = 0;
        *(u16 *)(s0 + 0x34) = (*(u16 *)(s0 + 0x34) | 0x41) & 0xEFFF;
        func_L00_0066CCE8(s0, 1);
    }
    {
        s32 v = *(s32 *)(s1 + 0x2D4);
        if (v != -1) {
            u8 *p = D_00222D14 + (v << 8);
            *(s32 *)(p + 0x98) = 0;
            *(u16 *)(p + 0x34) = (*(u16 *)(p + 0x34) | 0x41) & 0xEFFF;
            func_L00_0066CCE8(p, 1);
        }
    }
    {
        s32 v = *(s32 *)(s1 + 0x2D0);
        if (v != -1) {
            u8 *p = D_00222D14 + (v << 8);
            *(s32 *)(p + 0x98) = 0;
            *(u16 *)(p + 0x34) = (*(u16 *)(p + 0x34) | 0x41) & 0xEFFF;
            func_L00_0066CCE8(p, 1);
        }
    }
    {
        s32 v = *(s32 *)(s1 + 0x2BC);
        if (v != -1) {
            *(D_00222D14 + (v << 8) + 0x67) = 8;
        }
    }
    {
        s32 v = *(s32 *)(s1 + 0x2EC);
        if (v != -1) {
            u8 *p = D_00222D14 + (v << 8);
            if (p != 0 && *(s16 *)(p + 0xBC) == 0x10C3) {
                *(s32 *)(p + 0x98) = 0;
                *(u16 *)(p + 0x34) = (*(u16 *)(p + 0x34) | 0x41) & 0xEFFF;
                func_L00_0066CCE8(p, 1);
            }
        }
    }
}
