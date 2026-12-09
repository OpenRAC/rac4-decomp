/* cflags: -mno-split-addresses -fno-expensive-optimizations */
#include "common.h"

extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_005BBB48(void *a, u8 *p, s32 idx, s32 w);
extern void func_L00_005BBB90(void *a, u8 *p, s32 n, s32 flag);
extern void func_L01_00558718(s32 a0, char *p, s32 idx, s32 w1, s32 w2);
extern void func_L01_00558B80(void *context, u8 *state, s32 propagate);
extern void func_L01_00558E30(s32 arg0, u8 *list, s32 start, s32 count);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_222B28;
extern u32 D_222D2C;
extern s32 D_222DA0;

// Copies header bytes into the object, sets up its two lists, and updates the state byte at +0xBE.
s32 func_L01_004332B8(u8 *arg0, u8 *arg1, s32 arg2)
{
    u8 *temp_s4;
    s32 temp_s0;
    u32 temp_s1;
    s32 temp_v1;

    temp_s4 = arg1 + 0x40;
    *(s32 *)(arg1 + 0xF0) = arg1[8];
    *(s32 *)(arg1 + 0xF4) = arg1[9];
    *(s32 *)(arg1 + 0xF8) = arg1[10];
    *(s32 *)(arg1 + 0xFC) = arg1[11];
    func_L01_00558E30((s32)&D_222B28, temp_s4, (s32)(arg1 + 0x100), arg1[4]);
    temp_s0 = *(s32 *)(arg1 + 0x1C);
    temp_s1 = func_L00_005BD140(temp_s0, 0, 0.25f);
    func_L01_00558718((s32)&D_222B28, (char *)temp_s4, 0, temp_s1, temp_s0);
    func_L01_00558718((s32)&D_222B28, (char *)temp_s4, 1, temp_s1, temp_s0);
    if ((u32)arg0 < D_222D2C) {
        func_L00_005BBB48(&D_222B28, temp_s4, 0, (s32)(arg0 + 0x10));
        temp_v1 = *(s32 *)(arg1 + 0xC);
        if (temp_v1 != -1) {
            func_L00_005BBB48(&D_222B28, temp_s4, 1, D_222DA0 + (temp_v1 << 7) + 0x30);
        }
    }
    *(s32 *)(arg1 + 0x10) = arg2;
    if (arg2 != 0) {
        func_L00_005BBB90(&D_222B28, arg1 + 0x40, arg2, 1);
    }
    if (arg1[5] != 0) {
        arg0[0xBE] = (u8)(arg0[0xBE] | 4);
        func_L01_00591BD8(arg0, 1, -1);
    } else {
        func_L01_00558B80(&D_222B28, arg1 + 0x40, 1);
        arg0[0xBE] = (u8)(arg0[0xBE] & 0xFB);
        func_L01_00591BD8(arg0, 2, -1);
    }
    return 1;
}
