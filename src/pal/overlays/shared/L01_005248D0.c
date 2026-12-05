#include "pal/player_effect.h"

/* PAL: from rac3-decomp's func_L03_003DA058 */
void func_L01_005248D0(s32 a0) {
    f32 v;
    v = ((PalPlayerEffectSlot *)D_00230380)[a0].effect.fC;
    if (v != 0.0f) {
        func_L01_0051F7E0(a0, 1, v * 0.35f + 0.0f, 0.005f);
        func_L01_00537B20(a0, func_L01_00524958);
    }
}
