#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 D_0039D688[];

extern void func_00484098(u8 *);
extern void moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets(u8 *, void *, s32);
extern void nav_target_init(u8 *, u8 *, s32, f32, f32);
extern void moby_set_target_flags(u8 *, s32);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void spawn_link_clear(u8 *);
extern void moby_pool_release(u8 *);
extern void moby_unit_disable(u8 *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);

// Same family as func_L01_003D6998. In state 0: clears moby[0x64] (retail tests the two globals
// first but clears it either way, hence the two equal arms), sets up the parameters and picks
// state 11, 12 or 13. Returns 1, or 0 outside state 0.
s32 creature_23ff_init(u8 *moby) {
    u8 *vars;
    s32 n;
    u128 pos;
    f32 big;

    if (moby[0x20] != 0) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        moby[0x64] = 0;
    } else {
        moby[0x64] = 0;
    }
    big = 1.5f;
    func_00484098(moby);
    moby_motion_set_collision_size(moby, 0.7f, 0.1f, 0.8f, big);
    moby_motion_set_speed_params(moby, 0.0044444446f, 0.0044444446f, 0.058333337f, 0.09166667f, 0.0f, 0.0f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    moby_motion_set_anim_sets(moby, D_0039D688, 0);
    *(s32 *)(vars + 0xF0) |= 0x302;
    *(f32 *)(vars + 0x100) = 0.75f;
    *(f32 *)(vars + 0x104) = 1.25f;
    *(f32 *)(vars + 0x114) = 20.0f;
    nav_target_init(vars + 0x3E0, moby + 0x10, 0x8300, 1.0f, 4.0f);
    *(s16 *)(vars + 0x6C) = 1;
    *(s16 *)(vars + 0x6A) = 1;
    moby_set_target_flags(moby, 0x10);
    n = *(s32 *)(vars + 0x34C);
    if (n <= 0) {
        n = 1;
    }
    vars[0x378] = 20;
    vars[0x37A] = 14;
    vars[0x37E] = 1;
    *(f32 *)(vars + 0x35C) = 0.5f;
    *(s32 *)(vars + 0x34C) = n;
    *(f32 *)(vars + 0x348) = (f32)n;
    vars[0x350] = vars[0x350] == 0 ? 1 : vars[0x350];
    moby_reaction_vars_setup(moby, 0xA, -1, 1, -1, 0xFFFF, 0xFFFF, -1, -1);
    *(f32 *)(vars + 0xE4) = big;
    *(s32 *)(vars + 0xE8) = 4;
    vars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    if (vars[0x460] != 0) {
        spawn_link_clear(moby);
        if (vars[0x461] == 0) {
            moby_unit_disable(moby);
            moby_set_state(moby, 0xC, -1);
        } else {
            moby_set_state(moby, 0xB, -1);
        }
    } else {
        spawn_link_clear(moby);
        moby_pool_release(moby);
        moby_unit_disable(moby);
        moby_set_state(moby, 0xD, -1);
    }
    pos = *(u128 *)(moby + 0x10);
    *(u128 *)(vars + 0x4D0) = 0;
    *(s32 *)(vars + 0x4A0) = 0;
    *(s32 *)(vars + 0x4A4) = 0;
    *(s32 *)(vars + 0x4A8) = 0;
    *(u128 *)(vars + 0x4C0) = pos;
    *(f32 *)(vars + 0x494) = rand_range_signed(10.0f, 30.0f);
    *(f32 *)(vars + 0x4B4) = rand_range(3.7f, 4.3f);
    *(s16 *)(moby + 0x74) = 1;
    return 1;
}
