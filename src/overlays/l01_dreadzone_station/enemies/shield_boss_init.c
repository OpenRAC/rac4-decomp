#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_00506D68(void *);
extern void func_L00_005E75B0(void *, s32, s32, f32);
extern void func_L00_005F9BC0(void *);
extern void func_L00_005FA008(void *, void *, s32);
extern void func_L00_005FE398(void *, f32, f32, f32, f32);
extern void func_L00_005FE408(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L00_005FE4A8(void *, f32, f32, f32);
extern void func_L01_00569EA0(void *arg0);
extern void moby_scale_damage_vars_by_difficulty(void *, s32);
extern void moby_reaction_vars_setup();
extern s32 moby_set_anim_mask_bit(void *object, s32 arg1, s32 arg2);
extern s32 shield_boss_hero_defeat_count_short;
extern s32 shield_boss_anim_sets[];
f32 D_00222700 = 3.5f;

/* Initializes the boss moby and its variables: collision, motion and animation settings, and a
   health of 200 when none above 1 is set. */
void shield_boss_init(void *moby) {
    u8 *o = moby;
    u8 *vars = *(u8 **)(o + 0xAC);
    s32 i, fl, end, qi;
    u8 minimum;
    u8 *s0, *s3;
    u8 *q, *a;
    u8 *r;

    o[0x30] = 0xFF;
    *(s16 *)(o + 0x32) = 0xFF;
    for (i = 1; i < 0x21; i++) {
        moby_set_anim_mask_bit(o, i, 0);
    }
    *(s32 *)(vars + 0x52C) = 0;
    moby_reaction_vars_setup(o, 0x10, -1, 1, -1, 0xFFFF, 0xFFFF, -1, -1);
    if (o[0x54] != 1) {
        func_L00_005E75B0(o, 1, 0, 0.0f);
    }
    func_L00_005F9BC0(o);
    func_L00_005FE398(o, 1.0f, 1.0f, 2.0f, 6.0f);
    func_L00_005FE408(o, 0.0055555556900799274f, 0.0055555556900799274f, 0.0833333358168602f, 0.15000000596046448f, 0.13333334028720856f, 0.06666667014360428f, 0.18333333730697632f);
    func_L00_005FE4A8(o, 0.007757019251585007f, 0.007757019251585007f, 0.41887906193733215f);
    a = vars + 0x50;
    *(f32 *)(a + 0x10) = 1.5f;
    *(f32 *)(a + 0x14) = 0.25f;
    *(s32 *)(vars + 0x50) = ((*(s32 *)(vars + 0x50) | 2) & ~8) | 0x101;
    func_L00_005FA008(o, shield_boss_anim_sets, 0);
    r = vars + 0x280;
    q = vars + 0x310;
    *(s16 *)(q + 0x1C) = 3;
    *(s16 *)(q + 0x1A) = 1;
    *(f32 *)(q + 0x44) = 2.25f;
    *(s32 *)(q + 0x30) = *(s32 *)(vars + 0x490);
    *(s16 *)(r + 0x2C) = 8;
    *(u8 *)(r + 0x30) = 0x14;
    *(u8 *)(r + 0x32) = 0xE;
    D_00222700 = 3.5f;
    *(f32 *)(r + 0x14) = 3.5f;
    fl = *(s32 *)(r + 0x78);
    fl &= ~0x100;
    fl &= 0xFF7FFFFF;
    fl &= ~0x400;
    fl &= ~0x20;
    fl &= 0xFDFFFFFF;
    *(s32 *)(r + 0x78) = fl;
    *(u8 *)(r + 0x36) = 0;
    *(u8 *)(r + 0x3C) = 1;
    *(u8 *)(r + 0x44) = 1;
    if (*(s32 *)(r + 4) < 2) {
        *(s32 *)(r + 4) = 200;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    s0 = vars + 0x3F0;
    s3 = vars + 0x438;
    minimum = 2;
    qi = (s32)vars + 0x288;
    end = (s32)s3 - 0x1AD;
    do {
        if (*(u8 *)qi < minimum) *(u8 *)qi = minimum;
        qi++;
    } while (qi < end);
    moby_scale_damage_vars_by_difficulty(o, shield_boss_hero_defeat_count_short);
    *(f32 *)(s0 + 4) = 1.0f;
    *(s32 *)(s0 + 8) |= 4;
    *(u16 *)(o + 0x36) |= 0x10;
    func_L01_00569EA0(s3);
    func_00506D68(o);
}
