#include "common.h"

typedef int s128 __attribute__((mode(TI)));

extern s32 D_399B50[];
extern s32 D_399CD0[];
extern f32 D_399E50[];
u8 D_002218C8 __attribute__((section(".sdata"))) = 0;

extern void func_L01_005A37B8(void *object, s32 a1, s32 a2, s32 a3, s32 a4);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

/* Fills the shared 96-entry color and corner tables on the first call, then sets the moby up:
   keeps its position in its pvars and moves it to state 1. */
void func_L02_0047E8B0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;

    if (D_002218C8 == 0) {
        for (i = 0; i < 0x60; i++) {
            f32 u = (f32)(i & 1);
            f32 v = (f32)((i & 2) >> 1);
            D_399B50[i] = -1;
            D_399CD0[i] = 0x20FF8000;
            D_399E50[i * 2 + 1] = u;
            D_399E50[i * 2] = v;
        }
        D_002218C8 = 1;
    }
    func_L01_005A37B8(moby, 4, 1, 1, 0);
    *(s128 *)(vars + 0x110) = *(s128 *)(moby + 0x10);
    func_L01_00591BD8(moby, 1, -1);
}
