#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 rand_below(s32);
extern void func_00484098(u8 *);
extern s32 moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern s32 moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets(u8 *, u64 *, u64 *);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_nav_target_init(u8 *, void *, s32, f32, f32);
extern void func_L01_00569EA0(void *);
extern void combat_bot_respawn(u8 *);
extern void combat_bot_die(u8 *, s32);

extern u64 combat_bot_anim_sets[];

/* Initializes the bot: motion and collision settings, animation sets, health and weapon values,
   then respawns it or takes it out of play. */
void combat_bot_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *p50;
    u8 *p310;
    u8 *p280;
    u8 *p288;
    u8 *p3F0;
    u8 *p438;
    u8 *position;
    s32 i;

    if (rand_below(2) != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }

    func_00484098(moby);
    moby_motion_set_collision_size(moby, 1.0f, 0.5f, 1.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.0055555557f, 0.0055555557f, 0.050000004f, 0.10000001f, 0.06666667f, 0.06666667f, 0.18333334f);
    moby_motion_set_turn_rates(moby, 0.0034906587f, 0.0034906587f, 0.20943953f);

    p50 = pvars + 0x50;
    *(f32 *)(p50 + 0x10) = 0.5f;
    *(f32 *)(p50 + 0x110) = 0.3f;
    *(f32 *)(p50 + 0x14) = 0.5f;
    *(u32 *)(pvars + 0x50) |= 2;
    moby_motion_set_anim_sets(moby, combat_bot_anim_sets, NULL);

    moby_reaction_vars_setup(moby, 0x14, 7, 1, -1, 0xFFFF, 0xFFFF, -1, -1);

    p310 = pvars + 0x310;
    *(s16 *)(p310 + 0x1C) = 3;
    *(s16 *)(p310 + 0x1A) = 5;
    *(f32 *)(p310 + 0x44) = 2.25f;
    p280 = pvars + 0x280;
    *(s16 *)(p280 + 0x2C) = 8;
    p280[0x30] = 0x14;
    p280[0x32] = 0xE;
    *(f32 *)(p280 + 0x14) = 1.5f;
    p280[0x3C] = 1;
    p280[0x36] = 0;
    if (*(s32 *)(p280 + 4) < 2) {
        *(s32 *)(p280 + 4) = 0x64;
        *(f32 *)(pvars + 0x280) = (f32)*(s32 *)(pvars + 0x284);
    }

    position = moby + 0x10;
    p3F0 = pvars + 0x3F0;
    p438 = pvars + 0x438;
    p288 = pvars + 0x288;
    for (i = 0; i < 3; i++) {
        if (p288[i] < 2) {
            p288[i] = 1;
        }
    }

    moby_nav_target_init(moby, position, 0x8300, 1.0f, 4.0f);
    *(f32 *)(p3F0 + 4) = 1.0f;
    *(u32 *)(p3F0 + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_00569EA0(p438);

    if (pvars[0x458] != 0 && pvars[0x459] != 0) {
        combat_bot_respawn(moby);
    } else {
        combat_bot_die(moby, 1);
    }
}
