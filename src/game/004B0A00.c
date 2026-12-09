#include "common.h"

extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00504238(s32 handle, f32 a, f32 b);
extern s32 func_00504550(s32 handle, float *a, float *b);
extern s32 func_00504648(s32 handle, float *a, float *b);
extern s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 func_00505118(u32 id, s32 a, s32 b, s32 c, s32 d);

extern s32 D_221718;
extern s32 D_3095C0[];

/* Offset two UI elements vertically using the scaled height of element 3. */
void func_004B0A00(void) {
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2, w2, h2;
    f32 dy;

    func_00504648(func_004A1A60(&D_221718, 3), &x0, &y0);
    dy = (f32)D_3095C0[0] * y0;
    func_00504550(func_004A1A60(&D_221718, 0x22), &x1, &y1);
    func_00504238(func_004A1A60(&D_221718, 0x22), x1, y1 + dy);
    func_00505118(func_004A1A60(&D_221718, 2), (s32)&x2, (s32)&y2, (s32)&w2, (s32)&h2);
    func_00504840(func_004A1A60(&D_221718, 2), x2, y2, w2, h2 + dy);
}
