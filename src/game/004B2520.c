#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x78];
    s32 unk7C;
    u8 pad80[4];
    s32 unk84;
    u8 pad88[0xD8];
    u8 unk160;
} Type3096A8;

extern f32 func_004757E0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 arg0);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_00504550(s32 handle, float *a, float *b);
extern s32 D_00221748;
extern Type3096A8 D_003096A8;

/* Move item 7 to its target and start the 60-tick hold. */
void func_004B2520(void)
{
    f32 x;
    f32 y;

    if (D_003096A8.unk160 == 0) {
        D_003096A8.unk160 = 1;
        func_00497980(0x2A);
    }
    func_00504550(func_004A1A60(&D_00221748, 7), &x, &y);
    if (func_004757E0(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        func_00504238(func_004A1A60(&D_00221748, 7), x, y);
        return;
    }
    func_00497980(0x36);
    D_003096A8.unk7C = 0x3C;
    D_003096A8.unk160 = 0;
    D_003096A8.unk0++;
}
