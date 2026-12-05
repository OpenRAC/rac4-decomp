#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_004978C0(s32 i);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern u32 func_00549BB8(void *p, s32 idx);
extern int func_00549CA0(char *a, int b);
extern s32 func_0054A0C0(s32 item, s32 mode);
extern s8 D_0021F9B0[];
extern s8 D_0021F9B8[];
extern s32 D_003D22E0[];
extern s32 D_003D2320[];
extern s32 D_221888;
extern u8 D_30B7F8[];

/* Colours the eight slot rows by availability and prints each slot's count. */
void func_004C2750(void) {
    s32 idx = func_00505B20();
    u8 *p = D_30B7F8 + idx * 0x74;
    u8 *q = func_00510BE8(idx);
    s32 item = func_004978C0(*(s32 *)(p + 0xC));
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 n = func_00549CA0(*(char **)(q + 0x26E4), i + 1);
        s32 cnt = func_00549BB8(*(void **)(q + 0x26E4), i + 1);

        if (n > 0) {
            if (func_0054A0C0(item, i + 1) != 0) {
                if (*(s32 *)p == 2 && *(s32 *)(p + 0x18) == i) {
                    func_00505328(func_004A1A60(&D_221888, D_003D22E0[i * 2]), 0x80D0D0D0);
                    func_00505328(func_004A1A60(&D_221888, D_003D2320[i]), 0x80D0D0D0);
                } else {
                    func_00505328(func_004A1A60(&D_221888, D_003D22E0[i * 2]), 0x80808080);
                    func_00505328(func_004A1A60(&D_221888, D_003D2320[i]), 0x80808080);
                }
            } else {
                func_00505328(func_004A1A60(&D_221888, D_003D22E0[i * 2]), 0x80404040);
                func_00505328(func_004A1A60(&D_221888, D_003D2320[i]), 0x80404040);
            }
            if (cnt >= 100) {
                func_0011D920((s8 *)(p + 0x38 + i * 4), D_0021F9B8);
            } else {
                func_0011D920((s8 *)(p + 0x38 + i * 4), D_0021F9B0, cnt);
            }
        }
    }
    *(s32 *)(p + 8) &= ~0x20;
}
