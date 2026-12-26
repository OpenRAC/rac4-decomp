#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 shield_boss_anim_sets[];
extern s32 D_00223EA0;
f32 D_002227B0 = 0;

extern s32 moby_set_anim_mask_bit(u8 *, s32, s32);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_00484A60(u8 *);
extern void moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets_pal(u8 *, void *, s32);
extern void moby_scale_damage_vars_by_difficulty(u8 *, s32);
extern void func_L01_0056CA60(u8 *);
extern void shield_boss_revive(u8 *);

void shield_boss_init(u8 *moby) {
    u8 *vars;
    u8 *a;
    u8 *b;
    u8 *c;
    u8 *d;
    s32 f;
    u8 *e;
    u8 *p;
    s32 i;

    vars = *(u8 **)(moby + 0xAC);
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    for (i = 1; i < 0x21; i++) {
        moby_set_anim_mask_bit(moby, i, 0);
    }
    *(s32 *)(vars + 0x52C) = 0;
    moby_reaction_vars_setup(moby, 0x10, -1, 1, -1, 0xFFFF, 0xFFFF, -1, -1);
    if (moby[0x54] != 1) {
        moby_set_anim(moby, 1, 0, 0.0f);
    }
    func_00484A60(moby);
    moby_motion_set_collision_size(moby, 1.0f, 1.0f, 2.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.008f, 0.008f, 0.10000001f, 0.18f, 0.16000001f, 0.080000006f, 0.22000001f);
    moby_motion_set_turn_rates(moby, 0.011170108f, 0.011170108f, 0.50265485f);
    a = vars + 0x50;
    *(f32 *)(a + 0x10) = 1.5f;
    *(f32 *)(a + 0x14) = 1.25f;
    *(s32 *)(vars + 0x50) = ((*(s32 *)(vars + 0x50) | 2) & ~8) | 0x101;
    moby_motion_set_anim_sets_pal(moby, shield_boss_anim_sets, 0);
    b = vars + 0x310;
    *(s16 *)(b + 0x1C) = 3;
    *(s16 *)(b + 0x1A) = 1;
    *(f32 *)(b + 0x44) = 2.25f;
    *(s32 *)(b + 0x30) = *(s32 *)(vars + 0x490);
    c = vars + 0x280;
    *(s16 *)(c + 0x2C) = 8;
    c[0x30] = 20;
    c[0x32] = 14;
    D_002227B0 = 3.5f;
    *(f32 *)(c + 0x14) = 3.5f;
    f = *(s32 *)(c + 0x78);
    f &= ~0x100;
    f &= 0xFF7FFFFF;
    f &= ~0x400;
    f &= ~0x20;
    f &= 0xFDFFFFFF;
    c[0x36] = 0;
    c[0x3C] = 1;
    c[0x44] = 1;
    *(s32 *)(c + 0x78) = f;
    if (*(s32 *)(c + 4) < 2) {
        *(s32 *)(c + 4) = 200;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    d = vars + 0x3F0;
    e = vars + 0x438;
    p = vars + 0x288;
    for (i = 0; i < 3; i++) {
        if (p[i] < 2) {
            p[i] = 2;
        }
    }
    moby_scale_damage_vars_by_difficulty(moby, D_00223EA0);
    *(f32 *)(d + 4) = 1.0f;
    *(s32 *)(d + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_0056CA60(e);
    shield_boss_revive(moby);
}
