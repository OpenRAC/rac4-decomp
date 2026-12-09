/* cflags: -ffast-math */
#include "common.h"

extern void func_L15_004DD510(u8 *object, u16 value, f32 amount);
extern void func_L00_005E75B0(void *obj, s32 a, s32 b, f32 c);
extern void func_L15_004D6FD0(void *arg0, s32 arg1, s32 arg2);
extern void func_L15_004D6BA8(u8 *arg0, s32 arg1);
extern s32 func_L00_005E6058(void *, s32, s32);
extern f32 func_L01_00594AE8(f32 *state, f32 value, f32 limit);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 *D_362C38[];
extern s16 D_00222116;

/* Run the once-per-frame update of the object at arg0 and its linked state at +0xAC, then bump the counter at +0x6A. */
void func_L15_004DC2D0(u8 *arg0) {
    u8 *s3;
    u8 **s0;
    u8 *a0;
    s32 s2;
    s32 s4;
    s32 flag;
    s32 v;
    f32 f;

    v = arg0[0xBE];
    s3 = *(u8 **)(arg0 + 0xAC);
    if ((v & 2) == 0) {
        flag = 1;
        arg0[0xBE] = (u8)(v | 2);
    } else {
        flag = 0;
    }
    if (flag != 0) {
        func_L15_004DD510(arg0, 3, 3.0f);
        if (arg0[0x54] != 0xB) {
            func_L00_005E75B0(arg0, 0xB, 0xA, 0.0f);
        }
        func_L15_004D6FD0(arg0, 0, 0);
        func_L15_004D6BA8(arg0, 0);
    }
    if (*(s16 *)(s3 + 0x302) == 1) {
        s4 = 1;
        s2 = 9;
        func_L01_00594AE8((f32 *)(s3 + 0x260), 1.0f, 0.0166666675f);
        s0 = D_362C38;
        a0 = *s0;
        do {
            if (a0 != 0) {
                a0 += 0xA0;
                if (func_L00_005E6058(a0, *(s32 *)(s3 + 0x204), 0) == 0) {
                    s4 = 0;
                }
            }
            s0 += 1;
            s2 -= 1;
            a0 = *s0;
        } while (s2 >= 0);
        {
            s32 w = *(s32 *)(s3 + 0x1E4);
            if (s4 != 0) {
                if (w == 0) {
                    func_L15_004D6FD0(arg0, 1, 0);
                }
            } else if (w != 0) {
                func_L15_004D6FD0(arg0, 0, 0);
            }
        }
        if (s4 != 0 && *(s32 *)(s3 + 0x1E8) == 0 && *(f32 *)(s3 + 0x32C) != 0.0f) {
            func_L01_00591BD8(arg0, 0, 3);
            f = *(f32 *)(s3 + 0x50);
            *(f32 *)(s3 + 0x50) = (f > 100.0f) ? f : 100.0f;
            D_00222116 = 0;
            func_L15_004D6BA8(arg0, 1);
        }
    }
    *(u16 *)(arg0 + 0x6A) = (u16)(*(u16 *)(arg0 + 0x6A) + 1);
}
