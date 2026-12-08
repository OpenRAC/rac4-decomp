#include "common.h"
#include "pal/object_data.h"

f32 D_L01_002214D8 = 0.0f;
f32 D_L01_002214DC = 1.5707964f;
f32 D_L01_002214E0 = 3.1415927f;
f32 D_L01_002214E4 = 0.0f;
f32 D_L01_002214E8 = 0.0f;
f32 D_L01_002214EC = 0.0f;

extern s32 D_00222C28;

extern f32 func_004725D8(f32 low, f32 high);
extern f32 func_00454328(f32 angle, f32 step);
extern void func_004536B8(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void func_004509E0(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);

void func_L01_00436928(u8 *object) {
    const f32 *state = (const f32 *)((PalObject *)object)->data;
    const f32 *position = (const f32 *)(object + 0x10);

    D_L01_002214D8 = func_00454328(D_L01_002214D8, func_004725D8(-1.0f, -2.0f) * 0.017453292f);
    D_L01_002214E4 = func_00454328(D_L01_002214E4, func_004725D8(-2.0f, -4.0f) * 0.017453292f);
    D_L01_002214DC = func_00454328(D_L01_002214DC, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_L01_002214E8 = func_00454328(D_L01_002214E8, func_004725D8(-3.0f, -5.0f) * 0.017453292f);
    D_L01_002214E0 = func_00454328(D_L01_002214E0, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_L01_002214EC = func_00454328(D_L01_002214EC, func_004725D8(-1.0f, -4.0f) * 0.017453292f);

    func_004536B8(position, 0x49, 0x7F400505, 0, state[6] * 1.2f * 2.0f, 0.01f, D_L01_002214E8);
    func_004536B8(position, 0x49, 0x7F200505, 0, state[6] * 1.1f * 2.0f, 0.01f, -D_L01_002214EC);
    func_004536B8(position, 0x49, 0x7F400505, 0, state[6] * 0.9f * 2.0f, 0.01f, D_L01_002214E4);
    func_004536B8(position, 0x49, 0x7F200505, 0, state[6] * 2.0f, 0.01f, -D_L01_002214E4);
    func_004536B8(position, 0x4A, 0x7F400505, 0, state[6] * 1.2f * 2.0f, 0.01f, -D_L01_002214E8);
    func_004536B8(position, 0x4A, 0x7F200505, 0, state[6] * 1.1f * 2.0f, 0.01f, D_L01_002214EC);
    func_004536B8(position, 0x4A, 0x7F400505, 0, state[6] * 0.9f * 2.0f, 0.01f, -D_L01_002214E4);
    func_004536B8(position, 0x4A, 0x7F200505, 0, state[6] * 2.0f, 0.01f, D_L01_002214E4);

    func_004509E0(&D_00222C28, position, 0x47, 0x48, 0x35FF0032, state[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_L01_002214D8, -D_L01_002214E4, 0.0f, 0);
    func_004509E0(&D_00222C28, position, 0x47, 0x48, 0x35804020, state[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, -D_L01_002214DC, D_L01_002214E8, 0.05f, 0);
    func_004509E0(&D_00222C28, position, 0x47, 0x48, 0x357F2020, state[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_L01_002214E0, -D_L01_002214EC, 0.1f, 0);
}
