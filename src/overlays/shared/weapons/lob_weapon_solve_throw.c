#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 multiplayer_match_mode;
f32 throw_aim_max_range = 1.0f;
f32 throw_min_range = 1.0f;
f32 throw_gravity = 1.0f;
f32 player_throw_speed = 1.0f;
f32 lob_weapon_shot_speed = 1.0f;
extern void throw_solve_velocity(f32, f32, f32, f32, void *, void *, void *, s32, s32);
extern s32 projectile_path_trace_hit(f32, void *, void *, void *, void *, void *, void *, s32, s32, s32, s32);

/* Solves the velocity of a throw from the given start toward the stored target, then flies it
   ahead and stores whether it hits, where, and the surface direction. */
void lob_weapon_solve_throw(u8 *moby, u8 *hero, u128 start) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 max_range = 6.5f;
    u128 origin = start;
    if (*(s32 *)(hero + 0x1AE0) != 0) {
        max_range = throw_aim_max_range;
    }
    if (multiplayer_match_mode == 1) {
        throw_solve_velocity(throw_min_range, max_range, lob_weapon_shot_speed * 0.016666668f, throw_gravity * 0.00027777778f, hero, vars + 0x20, &origin, *(s32 *)(vars + 0x44), 0);
    } else {
        throw_solve_velocity(throw_min_range, max_range, player_throw_speed * 0.016666668f, throw_gravity * 0.00027777778f, hero, vars + 0x20, &origin, *(s32 *)(vars + 0x44), 0);
    }
    *(s32 *)(vars + 0x34) = projectile_path_trace_hit(throw_gravity * 0.00027777778f, hero, &origin, vars + 0x20, vars, vars + 0x10, moby, 1, 0, 0, 0);
}
