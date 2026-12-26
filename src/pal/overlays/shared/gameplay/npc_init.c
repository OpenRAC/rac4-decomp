#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 current_level;
extern s32 current_mission;
extern u8 npc_anim_sets[];

extern void func_L00_00714A60(u8 *);
extern void func_00484A60(u8 *);
extern void moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets_pal(u8 *, void *, s32);
extern void nav_target_init(u8 *, u8 *, s32, f32, f32);
extern void moby_set_target_flags(u8 *, s32);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void spawn_link_clear_pal(u8 *);
extern void moby_pool_release_pal(u8 *);
extern void moby_unit_disable_pal(u8 *);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);

// Same family as `flyer_init`. In state 0: sets up the moby's parameters, picks state 11 or 12
// (vars[0x460] set, by vars[0x461]) or 13 after three setup calls, stores two random values and
// scales +0x70 by 1.25 from its class. Returns 1, or 0 outside state 0.
s32 npc_init(u8 *moby) {
    u8 *vars;
    s32 n;
    s32 st;
    s32 m1;
    u128 position;
    f32 big;

    st = moby[0x20];
    if (st != 0) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    func_L00_00714A60(moby);
    big = 1.5f;
    func_00484A60(moby);
    moby_motion_set_collision_size(moby, 0.7f, 0.1f, 0.8f, big);
    moby_motion_set_speed_params(moby, 0.0064000003f, 0.0064000003f, 0.07000001f, 0.11000001f, 0.0f, 0.0f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.010053097f, 0.010053097f, 0.25132743f);
    moby_motion_set_anim_sets_pal(moby, npc_anim_sets, 0);
    *(f32 *)(vars + 0x104) = 1.25f;
    *(s32 *)(vars + 0xF0) |= 0x302;
    *(f32 *)(vars + 0x100) = 0.75f;
    *(f32 *)(vars + 0x114) = 15.0f;
    nav_target_init(vars + 0x3E0, moby + 0x10, 0x8300, 1.0f, 4.0f);
    *(s16 *)(vars + 0x6C) = 1;
    *(s16 *)(vars + 0x6A) = 1;
    moby_set_target_flags(moby, 0x10);
    n = *(s32 *)(vars + 0x34C);
    if (n <= st) {
        n = 1;
    }
    vars[0x378] = 20;
    vars[0x37A] = 14;
    *(f32 *)(vars + 0x35C) = 0.5f;
    vars[0x37E] = 0;
    *(s32 *)(vars + 0x34C) = n;
    *(f32 *)(vars + 0x348) = (f32)n;
    vars[0x350] = vars[0x350] == 0 ? 1 : vars[0x350];
    m1 = -1;
    moby_reaction_vars_setup(moby, 0xA, -1, 2, 7, 0xFFFF, 0xFFFF, -1, m1);
    *(f32 *)(vars + 0xE4) = big;
    *(s32 *)(vars + 0xE8) = 4;
    vars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    vars[0x2B8] = m1;
    if (vars[0x460] != 0) {
        spawn_link_clear_pal(moby);
        if (vars[0x461] == 0) {
            moby_unit_disable_pal(moby);
            func_00474368(moby, 0xC, -1);
        } else {
            func_00474368(moby, 0xB, -1);
        }
    } else {
        spawn_link_clear_pal(moby);
        moby_pool_release_pal(moby);
        moby_unit_disable_pal(moby);
        func_00474368(moby, 0xD, -1);
    }
    position = *(u128 *)(moby + 0x10);
    *(u128 *)(vars + 0x4D0) = 0;
    *(s32 *)(vars + 0x4A0) = 0;
    *(s32 *)(vars + 0x4A4) = 0;
    *(s32 *)(vars + 0x4A8) = 0;
    *(u128 *)(vars + 0x4C0) = position;
    *(f32 *)(vars + 0x494) = rand_range_signed_pal(10.0f, 30.0f);
    *(f32 *)(vars + 0x4B4) = rand_range_pal(3.7f, 4.3f);
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    if ((current_level == 1 || current_level == 0x15) && current_mission == 0x14) {
        *(s16 *)(moby + 0x32) = 0x100;
    }
    return 1;
}
