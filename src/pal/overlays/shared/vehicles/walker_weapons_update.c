#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 game_frame_count;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 D_00223AD0;
extern u128 vector_from_angles_pal(void *, f32, f32, f32);
extern u128 walker_get_gun_origin(void *);
extern s32 walker_aim_gun(void *, void *, void *, void *, void *, s32);
extern s32 walker_find_aim_target(void *, void *, void *, s32);
extern void walker_add_lock_target(void *, void *, s32);
extern void walker_mark_locked_targets(void *, void *, void *, u128, void *, s32);
extern s32 walker_next_target(void *, void *, void *);
extern s32 shot_net_note_fired(void *, s32, u8, s32, s32, s32);

/* Runs the walker weapons for the driver: fires a shot when the recoil timer allows, cycling six
   barrels, lets single-player input lock on and fire missiles. */
void walker_weapons_update(u8 *moby) {
    s32 muzzle[4];
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *vehicle = *(u8 **)(vars + 0x2E0);
    u8 *driver = *(u8 **)(vehicle + 0x2B8);
    u128 m;
    s32 target;
    s32 fire_now;
    u8 k;

    if (driver == 0) {
        return;
    }
    if (driver[0x266D] == 0) {
        return;
    }
    if (*(f32 *)(vehicle + 0x2E8) <= 0.0f) {
        return;
    }
    k = moby[0x67];
    if (k == 10) {
        return;
    }
    if (k == 11) {
        return;
    }
    if (k == 7) {
        return;
    }
    if (k == 8) {
        return;
    }
    fire_now = 0;
    if (0.0f < *(f32 *)(vars + 0x308)) {
        s32 t = (s32)((1.0f - *(f32 *)(vars + 0x308) / 0.26179942f) * 14.0f) + 3;
        fire_now = game_frame_count >= *(s32 *)(vars + 0x30C) + t;
    }
    m = vector_from_angles_pal(&D_00223AD0, 1.0f, *(f32 *)(vars + 0x2F8), -*(f32 *)(vars + 0x2FC));
    walker_get_gun_origin(moby);
    target = walker_aim_gun(moby, vars, driver, muzzle, vars + 0x2EC, 1);
    if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
        walker_add_lock_target(moby, vars, walker_find_aim_target(moby, vars, driver, 0));
        walker_mark_locked_targets(moby, vars, driver, m, vars + 0x338, 1);
    }
    if (fire_now) {
        shot_net_note_fired(driver, 0xF, vehicle[0x2DE], target, (s32)muzzle, 0);
        vehicle[0x2DE] = (vehicle[0x2DE] + 1) % 6;
        *(s32 *)(vars + 0x30C) = game_frame_count;
    }
    if (D_0021E8A4 != 0 || coop_campaign_active != 0) {
        return;
    }
    if (vars[0x33D] != 0) {
        target = walker_next_target(moby, vars, muzzle);
        shot_net_note_fired(driver, 0x10, vars[0x33D], target, (s32)muzzle, 0);
        vars[0x33D] = 0;
    }
}
