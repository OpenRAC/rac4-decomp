/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x31];
    u8 f31;
    u8 pad32[0x2];
    u16 mode_flags;
} PickupModelMoby;

typedef struct {
    s32 weapon;
    PickupModelMoby *model;
    s16 ammo;
    s16 respawn_seconds;
    s16 timer;
    s16 expires;
    u8 pad10[0x8];
    s32 f18;
} WeaponPickupVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    WeaponPickupVars *vars;
    u8 padB0[0xE];
    u8 entered;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

extern s32 *hero_count_ptr;

extern s32 timer_tick_short(s16 *);
extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern Player *local_hero_get(s32);
extern void *func_L00_005DB7B8(void);
extern void weapon_loan_give(void *, s32, s32, s32);
extern void weapon_pickup_init(Moby *);
extern void weapon_pickup_update_part(Moby *, PickupModelMoby *);
extern s32 weapon_pickup_fall_step(Moby *);
extern s32 weapon_pickup_spawn_weapon_model(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void show(WeaponPickupVars *vars) {
    vars->model->mode_flags &= ~1;
    vars->model->f31 = 1;
}

static __inline__ void hide(WeaponPickupVars *vars) {
    vars->model->mode_flags |= 1;
    vars->model->f31 = 0;
}

static __inline__ f32 square_distance(vu0_q from, vu0_q to) {
    vu0_q saved[1];
    vu0_q offset = vu0_sub_xyz(from, to);
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(offset), vu0_ones());

    saved[0] = sum;
    return vec_x(sum);
}

/* Updates a weapon that lies in the level: gives it to the first player within 2 units, then waits until it comes
   back or goes away with it. */
void weapon_pickup_update(Moby *moby) {
    WeaponPickupVars *vars;
    s32 i;

    if (moby->state == 0) {
        weapon_pickup_init(moby);
    }
    vars = moby->vars;
    switch (moby->state) {
    case 1:
        if (vars->model == 0 && !weapon_pickup_spawn_weapon_model(moby)) {
            moby_delete(moby);
            return;
        }
        if (state_begins(moby)) {
            show(vars);
        }
        weapon_pickup_update_part(moby, vars->model);
        if (vars->expires != 0 && timer_tick_short(&vars->timer)) {
            moby_delete(moby);
            return;
        }
        for (i = 0; i < *hero_count_ptr; i++) {
            if (square_distance(local_hero_get(i)->position, moby->position) < 4.0f) {
                hide(vars);
                weapon_loan_give(func_L00_005DB7B8(), i, vars->weapon, vars->ammo);
                if (vars->respawn_seconds > 0) {
                    moby_set_state(moby, 2, -1);
                } else if (vars->f18 <= 0) {
                    moby_delete(moby);
                }
                return;
            }
        }
        break;
    case 2:
        if (state_begins(moby)) {
            vars->timer = vars->respawn_seconds * 60.0f;
        }
        if (timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4: {
        s32 done;

        if (vars->model == 0 && !weapon_pickup_spawn_weapon_model(moby)) {
            moby_delete(moby);
            return;
        }
        if (state_begins(moby)) {
            show(vars);
        }
        done = weapon_pickup_fall_step(moby);
        weapon_pickup_update_part(moby, vars->model);
        if (done) {
            vars->timer = 480;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
}
