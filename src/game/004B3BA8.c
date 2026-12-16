#include "common.h"
typedef struct {
    s32 unk0;
    u8 pad4[0x80];
    s32 unk84;
    u8 pad88[0xD8];
    u8 unk160;
} Type3096A8;
extern Type3096A8 D_003096A8;
extern s32 D_002214D0;
extern s32 D_00221748;
extern s32 func_004A1A60(s32 *arg0, s32 arg1);

extern u32 D_0021F354;

extern f32 func_004757E0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 sound);
extern s32 func_00504238(s32 handle, f32 x, f32 y);
extern s32 func_00504550(s32 handle, f32 *x, f32 *y);
extern s32 func_0048A2F8(void *manager, u32 id, f32 duration);
extern s32 func_0048A230(s32 unused, s32 id, s32 *out);
extern void func_00497EB8(s32 arg0, s32 arg1);

/* Slide items 7, 15 and 1 to their targets; once none moved and the request check returns 0, advance the menu state. */
void func_004B3BA8(void)
{
    f32 x;
    f32 y;
    s32 busy = 0;

    if (D_003096A8.unk160 == 0) {
        D_003096A8.unk160 = 1;
        func_00497980(0x2D);
        func_0048A2F8(&D_002214D0, D_0021F354, 0.5f);
    }
    func_00504550(func_004A1A60(&D_00221748, 7), &x, &y);
    if (func_004757E0(&x, -0.5f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_00504238(func_004A1A60(&D_00221748, 7), x, y);
    }
    func_00504550(func_004A1A60(&D_00221748, 0xF), &x, &y);
    if (func_004757E0(&x, 1.35f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_00504238(func_004A1A60(&D_00221748, 0xF), x, y);
    }
    func_00504550(func_004A1A60(&D_00221748, 1), &x, &y);
    if (func_004757E0(&y, 0.7f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_00504238(func_004A1A60(&D_00221748, 1), x, y);
    }
    if (func_0048A230((s32)&D_002214D0, D_0021F354, NULL) != 0) {
        busy = 1;
    }
    if (busy == 0) {
        D_003096A8.unk160 = 0;
        D_003096A8.unk0++;
        func_00497EB8(0, 0);
    }
}
