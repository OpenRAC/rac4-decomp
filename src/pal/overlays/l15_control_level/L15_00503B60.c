#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby {
    u8 _p0[0x10];
    u128 x10;
    u8 _p20[3];
    u8 x23;
    u8 _p24[0x31 - 0x24];
    u8 x31;
    u8 _p32[2];
    u16 x34;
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

void func_L15_00503B60(void)
{
    s32 i;

    D_0023C200.x1FC->x34 |= 0x2000;
    if (D_0023C200.x74 == 0x53) {
        D_0021E344 = 0x32;
    }
    if (D_002224E0 >= 0.0f) {
        D_002224E0 -= 0.05f;
    }
    if (D_0021E344 == 0) {
        if (D_0023C200.x1FC->x23 != 0x7F) {
            D_0023C200.x1FC->x23 += 4;
        }
    }
    if (D_0021E344 > 0) {
        D_0023C200.x1FC->x31 = 0;
        D_0023C200.x1FC->x23 = 0;
        if (D_0023C200.x74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_L01_003DA7B8(D_0023C200.x1FC->x10, 1.0f);
            }
        }
        for (i = 0; i < ((75 - D_0021E344) / 8) * 0.5f; i++) {
            func_L02_004E5870(D_0023C200.x1FC->x10, 1.0f);
        }
        if (func_00453CE8(&D_0021E344) != 0) {
            D_002224E0 = 0.6f;
            D_0023C200.x1FC->x31 = 1;
            D_0023C200.x1FC->x23 = 3;
        }
    }
}
