#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} Type1;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 f31;
    u8 f32;
} Type2;

extern void func_L01_0052CD90(void);
extern void func_L00_00599350(void);
extern void func_L00_00596C30(s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_005972F8(s32, s32, s32, s32);
extern Type1 D_0022FEA0[];
extern Type2 D_003B3A40[];
extern s16 D_001DFC4A[];
s32 D_0021E214 = 0;
s32 D_0021E274 = 0;

/* Resets the scene screen settings and applies them: clears the source record, sets up
   D_003B3A40 (differently when D_0021E274 is set), then updates the screen from the moby or the
   quad source if one is set. */
void func_L01_0052C4C8(void) {
    D_0022FEA0[0].f0 = 0;
    D_0022FEA0[0].f4 = 0;
    D_0022FEA0[0].f8 = 0;
    D_0022FEA0[0].fC = 0;
    D_0022FEA0[0].f10 = 0;
    D_0022FEA0[0].f11 = 0;
    D_0022FEA0[0].f14 = 1.0f;
    D_0022FEA0[0].f18 = 1;
    D_003B3A40[0].f20 = D_0021E214;
    D_003B3A40[0].f2C = 1;
    if (D_0021E274 != 0) {
        D_003B3A40[0].f30 = 9;
        D_003B3A40[0].f31 = 1;
        D_003B3A40[0].f32 = 1;
    } else {
        D_003B3A40[0].f30 = 0;
        D_003B3A40[0].f31 = 0;
        D_003B3A40[0].f32 = 0;
    }
    func_L01_0052CD90();
    if (D_001DFC4A[0] != 0) {
        func_L00_00599350();
    }
    if (D_0022FEA0[0].f0 != 0) {
        func_L00_00596C30(D_0022FEA0[0].f0, D_0022FEA0[0].f8, D_0022FEA0[0].fC, D_0022FEA0[0].f10, 0, 1, 0);
    } else if (D_0022FEA0[0].f4 != 0) {
        func_L00_005972F8(D_0022FEA0[0].f4, D_0022FEA0[0].f8, D_0022FEA0[0].fC, D_0022FEA0[0].f10);
    }
}
