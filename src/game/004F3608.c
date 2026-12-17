#include "common.h"

typedef struct State {
    u8 p0[0x1C4];
    s32 screen;
    s32 p1C8;
    s32 menu;
} State;
extern State D_00171948;
extern s32 D_0022108C, D_0021DA78, D_002211CC;
f32 D_00220970 = 0.0f;
extern void func_00448C68(s32);
extern void func_004E7990(s32, u64, u64);
extern u64 func_00448F98(s32, s32);
extern void func_0044A080(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void func_0045EE90(s32, s32, u64, f32, f32, f32, f32, f32);
extern void func_00448D98(void);
extern void func_00449BF8(s32, s32, s32, s32);
void func_004F3608(void)
{
    s32 period;
    f32 angle;
    f32 size;
    if ((u32)D_00171948.screen - 15U <= 1U || D_00171948.menu == 15 || (D_0022108C != 0 && D_0021DA78 >= 0)) {
        func_00448C68(1);
        period = 55;
        size = 272.0f;
        func_004E7990(0x42, 0x8000000044UL, 0);
        func_004E7990(0x47, 0x3004B, 0);
        func_0044A080(425, 250, 64, 64, 0, 0, 64, 64, 0x80808080UL, func_00448F98(3, 1));
        angle = (f32)(D_002211CC % period) * -6.2831854820251465f / (f32)period;
        func_0045EE90(64, 64, func_00448F98(4, 1), 7312.0f, 4512.0f, size, size, angle);
        func_00448D98();
        if ((u32)D_00171948.screen - 15U <= 1U || D_00171948.menu == 15)
            D_0022108C = 30;
        else
            D_0022108C = (s32)((u32)D_0022108C - 1U);
    }
    func_004E7990(0x42, 0x8000000044UL, 0);
    func_00449BF8(0, 0, 0, (s32)(D_00220970 * 128.0f));
}
