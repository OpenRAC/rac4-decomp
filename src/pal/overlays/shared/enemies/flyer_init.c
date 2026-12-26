#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern u8 flyer_anim_sets[];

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

// In state 0: sets up the moby's parameters (vars+0xE0..+0x114, +0x348..+0x37E), picks state 13 or
// 14 (vars[0x460] set, by vars[0x461]) or 15 after three setup calls, and stores two random
// values at vars+0x494 and +0x498. Returns 1, or 0 outside state 0.
s32 flyer_init(u8 *moby) {
    u8 *pvars;
    s32 n;
    u128 pos;
    f32 big;
    f32 zero;

    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0xAC);
    if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
        moby[0x64] = 0;
    }
    big = 1.5f;
    func_00484A60(moby);
    zero = 0.0f;
    moby_motion_set_collision_size(moby, 0.7f, 0.1f, 0.8f, big);
    moby_motion_set_speed_params(moby, 0.040000003f, 0.040000003f, 0.50000006f, 1.0000001f, zero, zero, 1.0000001f);
    moby_motion_set_turn_rates(moby, 0.010053097f, 0.010053097f, 0.25132743f);
    moby_motion_set_anim_sets_pal(moby, flyer_anim_sets, 0);
    *(f32 *)(pvars + 0x100) = zero;
    *(f32 *)(pvars + 0x104) = zero;
    *(s32 *)(pvars + 0xF0) |= 0x20302;
    *(f32 *)(pvars + 0x114) = 15.0f;
    nav_target_init(pvars + 0x3E0, moby + 0x10, 0x8000, 1.0f, 4.0f);
    *(s16 *)(pvars + 0x6C) = 1;
    *(s16 *)(pvars + 0x6A) = 1;
    moby_set_target_flags(moby, 0x10);
    n = *(s32 *)(pvars + 0x34C);
    if (n <= 0) {
        n = 1;
    }
    pvars[0x378] = 20;
    pvars[0x37A] = 14;
    *(f32 *)(pvars + 0x35C) = 0.2f;
    pvars[0x37E] = 0;
    *(s32 *)(pvars + 0x34C) = n;
    *(f32 *)(pvars + 0x348) = (f32)n;
    pvars[0x350] = pvars[0x350] == 0 ? 1 : pvars[0x350];
    moby_reaction_vars_setup(moby, 0xC, -1, 5, -1, 0xFFFF, 0xFFFF, 0xB, -1);
    *(f32 *)(pvars + 0xE4) = big;
    *(s32 *)(pvars + 0xE8) = 4;
    pvars[0xE0] = 0;
    *(u16 *)(moby + 0x36) |= 0x10;
    if (pvars[0x460] != 0) {
        spawn_link_clear_pal(moby);
        if (pvars[0x461] == 0) {
            moby_unit_disable_pal(moby);
            func_00474368(moby, 0xE, -1);
        } else {
            func_00474368(moby, 0xD, -1);
        }
    } else {
        spawn_link_clear_pal(moby);
        moby_pool_release_pal(moby);
        moby_unit_disable_pal(moby);
        func_00474368(moby, 0xF, -1);
    }
    pos = *(u128 *)(moby + 0x10);
    *(u128 *)(pvars + 0x4F0) = 0;
    *(s32 *)(pvars + 0x4A0) = 0;
    *(s32 *)(pvars + 0x4A4) = 0;
    *(s32 *)(pvars + 0x4A8) = 0;
    *(u128 *)(pvars + 0x4E0) = pos;
    *(f32 *)(pvars + 0x494) = rand_range_signed_pal(10.0f, 30.0f);
    *(f32 *)(pvars + 0x498) = rand_range_pal(3.7f, 4.3f);
    return 1;
}
