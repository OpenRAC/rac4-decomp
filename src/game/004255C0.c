#include "common.h"
#include "pal/object_data.h"

f32 D_0021E688 = 0.0f;
f32 D_0021E68C = 1.5707964f;
f32 D_0021E690 = 3.1415927f;
f32 D_0021E694 = 0.0f;
f32 D_0021E698 = 0.0f;
f32 D_0021E69C = 0.0f;

extern s32 D_00221288;

extern f32 func_004725D8(f32 low, f32 high);
extern f32 func_00453B10(f32 angle, f32 step);
extern void func_00452E98(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void func_00450220(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);

// Steps six angles through func_00453B10 by func_004725D8(low, high) degrees, then makes eight
// func_00452E98 calls (0x49, 0x4A) and three func_00450220 calls at the object position, sized from data word 22.
void func_004255C0(u8 *object) {
    const f32 *state = (const f32 *)((PalObject *)object)->data;
    const f32 *position = (const f32 *)(object + 0x10);

    D_0021E688 = func_00453B10(D_0021E688, func_004725D8(-1.0f, -2.0f) * 0.017453292f);
    D_0021E694 = func_00453B10(D_0021E694, func_004725D8(-2.0f, -4.0f) * 0.017453292f);
    D_0021E68C = func_00453B10(D_0021E68C, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_0021E698 = func_00453B10(D_0021E698, func_004725D8(-3.0f, -5.0f) * 0.017453292f);
    D_0021E690 = func_00453B10(D_0021E690, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_0021E69C = func_00453B10(D_0021E69C, func_004725D8(-1.0f, -4.0f) * 0.017453292f);

    func_00452E98(position, 0x49, 0x7F400505, 0, state[22] * 1.2f * 2.0f, 0.01f, D_0021E698);
    func_00452E98(position, 0x49, 0x7F200505, 0, state[22] * 1.1f * 2.0f, 0.01f, -D_0021E69C);
    func_00452E98(position, 0x49, 0x7F400505, 0, state[22] * 0.9f * 2.0f, 0.01f, D_0021E694);
    func_00452E98(position, 0x49, 0x7F200505, 0, state[22] * 2.0f, 0.01f, -D_0021E694);
    func_00452E98(position, 0x4A, 0x7F400505, 0, state[22] * 1.2f * 2.0f, 0.01f, -D_0021E698);
    func_00452E98(position, 0x4A, 0x7F200505, 0, state[22] * 1.1f * 2.0f, 0.01f, D_0021E69C);
    func_00452E98(position, 0x4A, 0x7F400505, 0, state[22] * 0.9f * 2.0f, 0.01f, -D_0021E694);
    func_00452E98(position, 0x4A, 0x7F200505, 0, state[22] * 2.0f, 0.01f, D_0021E694);

    func_00450220(&D_00221288, position, 0x47, 0x48, 0x35FF0032, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_0021E688, -D_0021E694, 0.0f, 0);
    func_00450220(&D_00221288, position, 0x47, 0x48, 0x35804020, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, -D_0021E68C, D_0021E698, 0.05f, 0);
    func_00450220(&D_00221288, position, 0x47, 0x48, 0x357F2020, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_0021E690, -D_0021E69C, 0.1f, 0);
}
