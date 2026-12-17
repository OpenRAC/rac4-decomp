#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x160 - 4];
    u8 f160;
    u8 pad161[3];
    s32 f164;
} Unk30F4A8;

extern Unk30F4A8 D_003096A8;
extern u8 D_00221748;

s32 func_004A1A60(void *, s32);
void func_00504550(s32, f32 *, f32 *);
f32 func_004757E0(f32 *, f32, f32, f32);
void func_00504238(s32, f32, f32);

void func_004B2610(void) {
    f32 sp0;
    f32 sp4;

    if (D_003096A8.f164 != 0) {
        func_00504550(func_004A1A60(&D_00221748, 7), &sp0, &sp4);
        if (func_004757E0(&sp4, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            func_00504238(func_004A1A60(&D_00221748, 7), sp0, sp4);
        } else {
            D_003096A8.f160 = 0;
            D_003096A8.f0++;
        }
    } else {
        D_003096A8.f160 = 0;
        D_003096A8.f0++;
    }
}
