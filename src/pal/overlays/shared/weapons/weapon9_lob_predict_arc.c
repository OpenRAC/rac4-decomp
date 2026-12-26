#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 x10[0x10];
    u8 throw_velocity[0x10];
    s32 x30;
    u8 pad34[0x44 - 0x34];
    s32 x44;
} LobWeaponVars;

typedef struct {
    u8 pad0[0xAC];
    LobWeaponVars *xAC;
} Mob;

f32 weapon9_lob_max_range = 0;
f32 weapon9_lob_min_range = 0;
f32 lob_gravity = 0;
f32 lob_throw_speed_full = 0;

extern void throw_solve_velocity(void *, void *, u128 *, f32, f32, s32, f32, f32, s32);
extern s32 projectile_path_trace_hit(void *, u128 *, void *, LobWeaponVars *, void *, Mob *, s32, s32, s32, s32, f32);

/* Solves the throw velocity for the muzzle position and predicts the arc from it, storing the
   result in pvars. */
void weapon9_lob_predict_arc(Mob *moby, void *hero, u128 muzzle) {
    u128 position_buf[1];
    LobWeaponVars *vars;
    u128 *position = position_buf;

    position_buf[0] = muzzle;
    vars = moby->xAC;

    throw_solve_velocity(hero, vars->throw_velocity, position, weapon9_lob_min_range, weapon9_lob_max_range, vars->x44,
                  lob_throw_speed_full * 0.0200000014f, lob_gravity * 0.000400000019f, 0);
    vars->x30 = projectile_path_trace_hit(hero, position, vars->throw_velocity, vars, vars->x10, moby, 1, 0, 0, 0, lob_gravity * 0.000400000019f);
}
