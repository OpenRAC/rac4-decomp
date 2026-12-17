#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[3];
    u8 x23;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 x34;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
} Arena;

extern Arena D_0023C100;
extern f32 D_002223E0;
s32 D_0021E2C4 = 0;

extern void func_L01_003DA310(u128, f32);
extern void func_L02_004E3940(u128, f32);
extern s32 func_004534D0(s32 *);

void func_L15_00501AF8(void) {
    s32 i;

    D_0023C100.x1FC->x34 |= 0x2000;
    if (D_0023C100.x74 == 0x64) {
        D_0021E2C4 = 0x3C;
    }
    if (D_002223E0 >= 0.0f) {
        D_002223E0 = D_002223E0 - 0.05f;
    }
    if (D_0021E2C4 == 0) {
        if (D_0023C100.x1FC->x23 != 0x7F) {
            D_0023C100.x1FC->x23 += 4;
        }
    }
    if (D_0021E2C4 > 0) {
        D_0023C100.x1FC->x31 = 0;
        D_0023C100.x1FC->x23 = 0;
        if (D_0023C100.x74 % 10 == 0) {
            for (i = 0; i < 200; i++) {
                func_L01_003DA310(D_0023C100.x1FC->x10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x5A - D_0021E2C4) / 8) * 0.5f; i++) {
            func_L02_004E3940(D_0023C100.x1FC->x10, 1.0f);
        }
        if (func_004534D0(&D_0021E2C4)) {
            D_002223E0 = 0.6f;
            D_0023C100.x1FC->x31 = 1;
            D_0023C100.x1FC->x23 = 3;
        }
    }
}
