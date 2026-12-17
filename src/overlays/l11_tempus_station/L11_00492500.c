/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern s32 D_0021DDB8;
extern PalEffectQuad D_00222550;

extern s32 func_004E1978(s32 arg0, s16 arg1);
extern s32 func_004E1F90(s32 arg0, s32 arg1, void *arg2);
extern void func_0046BDD0(void *arg0);
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L11_00492720(u8 *moby);
extern f32 func_L11_00492768(u8 *moby);

// Runs func_L11_00492720 when state +0x20 is 0, refills the s16 at +0x6E from
// func_004E1F90 when it is -1 or func_004E1978 returns 0 for it, sets +0x60 from func_00453C68(0x40404040, -1, t) with t taken from
// D_0021DDB8 % 55 through func_00453940, and in state 1 subtracts func_L11_00492768's damage from
// vars+0x50, spawning the func_0041B500 effect and calling func_0046BDD0 when it drops to 0 or below.
void func_L11_00492500(u8 *moby) {
    u8 *vars;
    f32 damage;

    if (moby[0x20] == 0) {
        func_L11_00492720(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    if (*(s16 *)(moby + 0x6E) != -1 && func_004E1978((s32)moby, *(s16 *)(moby + 0x6E)) == 0) {
        *(s16 *)(moby + 0x6E) = -1;
    }
    if (*(s16 *)(moby + 0x6E) == -1) {
        *(s16 *)(moby + 0x6E) = func_004E1F90(0, 4, moby);
    }
    *(s32 *)(moby + 0x60) = func_00453C68(
        0x40404040, -1,
        (func_00453940((f32)(D_0021DDB8 % 55) / 55.0f * 2.0f * 3.1415927f - 3.1415927f) + 1.0f) * 0.5f);
    if (moby[0x20] == 1) {
        damage = func_L11_00492768(moby);
        if (damage > 0.0f) {
            *(f32 *)(vars + 0x50) -= damage;
            if (*(f32 *)(vars + 0x50) <= 0.0f) {
                func_0041B500(*(PalEffectQuad *)(moby + 0x10), PAL_COLORED_EFFECT_ARGS(1.0f), D_00222550);
                func_0046BDD0(moby);
            }
        }
    }
}
