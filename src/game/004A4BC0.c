/* cflags: @divpad */
#include "common.h"

/* Updates the slot selected by func_00505B20 from the scan result: the flag clear and the mode calls that follow it */
extern f32 func_00475710(f32, f32, f32);
extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void func_0049DF30(s32 param_a, s32 param_b, s32 source);
extern void func_0049DFA8(s32 mode, s32 index);
extern void func_0049DFF8(s32 player, s32 index);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B20(void);
extern s32 D_0021EDD4;
extern u8 D_307B58[];
extern u8 D_307C3C[];

void func_004A4BC0(void)
{
    u8 *base;
    u8 *b4;
    f32 temp_f20;
    s32 *temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 *temp_a0;

    temp_s2 = D_0021EDD4;
    if (temp_s2 == 1) {
        temp_v0 = func_00505B20();
        base = D_307C3C;
        b4 = base + 4;
        temp_v1 = temp_v0 * 0xEC;
        temp_s1 = (s32 *)(temp_v1 + b4);
        temp_v0_2 = func_00497768((s32 *)(temp_v1 + base), temp_s1, 0x19);
        if (temp_v0_2 == temp_s2) {
            func_0049DF30(temp_v0, 0, 0xE000C);
        }
        temp_f20 = (f32)*temp_s1 / 25.0f;
        func_00505410(0xE000C, func_00475710(temp_f20, 0.8f, 1.0f));
        if (0.0f < temp_f20) {
            func_0049DFA8(temp_v0, 0);
        } else {
            func_0049DFF8(temp_v0, 0);
        }
        if (temp_v0_2 == 2) {
            temp_a0 = (s32 *)(D_307B58 + temp_v0 * 0xEC);
            *temp_a0 &= -0x11;
        }
    }
}
