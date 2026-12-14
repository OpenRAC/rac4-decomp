#include "common.h"

extern void func_00452E98(const f32 *, s32, u32, s32, f32, f32, f32);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_004725D8(f32, f32);

u32 D_002226E4 = 0;
u32 D_002226E8 = 0;
f32 D_002226EC = 0;
f32 D_002226F0 = 0;
f32 D_002226F4 = 0;

typedef struct {
    char f0[0x10];
    f32 f10[39];
    f32 *fAC;
} Type1;

/* Updates the animation phase and draws three effects at the object position. */
void func_L01_00502A58(Type1 *object)
{
    f32 *angles = object->fAC;
    f32 phase = func_00453940(D_002226EC);
    u32 color;
    f32 rate;
    f32 *position = object->f10;

    color = func_00453C68(D_002226E4, D_002226E8, phase * 0.5f + 0.5f);
    rate = func_004725D8(D_002226F0, D_002226F4);
    D_002226EC = func_00453B10(D_002226EC, rate * 0.017453292f * 0.016666668f);
    func_00452E98(position, 0x43, color, 1, 1.0f, -0.1f, angles[0]);
    func_00452E98(position, 0x31, 0x7FFFFFFF, 1, 0.3f, 0.0f, -angles[1]);
    func_00452E98(position, 0x4B, 0x7F7F7F10, 3, 0.75f, 0.025f, -angles[0]);
}
