#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 _p0[0x10];
    u128 position;
    u8 _p20[3];
    u8 opacity;
    u8 _p24[0x31 - 0x24];
    u8 visible;
    u8 _p32[2];
    u16 flags;
} Moby;

typedef struct Vars {
    u8 _p0[0x74];
    s32 x74;
    u8 _p78[0x1FC - 0x78];
    Moby *x1FC;
} Vars;

extern Vars D_0023C200;
extern f32 D_002224E0;
s32 D_0021E344 = 0;

extern void func_L01_003DA7B8(u128, f32);
extern void func_L02_004E5870(u128, f32);
extern s32 func_00453CE8(s32 *);

/* Scripted scene step: fades one of the scene's mobys in, then from scene clock 83 hides it for
   about 50 frames behind spawned sparks and specks. */
void func_L15_00503B60(void)
{
    s32 i;

    D_0023C200.x1FC->flags |= 0x2000;
    if (D_0023C200.x74 == 0x53) {
        D_0021E344 = 0x32;
    }
    if (D_002224E0 >= 0.0f) {
        D_002224E0 -= 0.05f;
    }
    if (D_0021E344 == 0) {
        if (D_0023C200.x1FC->opacity != 0x7F) {
            D_0023C200.x1FC->opacity += 4;
        }
    }
    if (D_0021E344 > 0) {
        D_0023C200.x1FC->visible = 0;
        D_0023C200.x1FC->opacity = 0;
        if (D_0023C200.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA7B8(D_0023C200.x1FC->position, 1.0f);
            }
        }
        for (i = 0; i < ((75 - D_0021E344) / 8) * 0.5f; i++) {
            func_L02_004E5870(D_0023C200.x1FC->position, 1.0f);
        }
        if (func_00453CE8(&D_0021E344) != 0) {
            D_002224E0 = 0.6f;
            D_0023C200.x1FC->visible = 1;
            D_0023C200.x1FC->opacity = 3;
        }
    }
}
