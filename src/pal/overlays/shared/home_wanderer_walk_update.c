/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x123];
    u8 f123;
    u8 p124[0x490 - 0x124];
    f32 roam_radius;
    f32 f494;
    f32 walk_speed;
    f32 f49C;
    s32 walk_frames;
    u8 p4A4[0x4B0 - 0x4A4];
    vu0_q home;
    vu0_q goal;
} Vars;

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0xAC - 0x21];
    Vars *vars;
    u8 pB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 p8[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

extern s32 home_wanderer_init(Moby *);
extern s32 home_wanderer_update_hits(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 home_wanderer_die(Moby *);
extern void des_method_set_decrypt_key(Moby *);
extern void func_L01_004C6608(Moby *, s32);
extern void home_wanderer_update_motion(Moby *);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

/* Updates an object that walks to points picked at random round its home: at the start of the state it picks a time and
   a point on the ground, and it starts over when it has arrived or the time is up. */
void home_wanderer_walk_update(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown;

    if (home_wanderer_init(moby)) {
        return;
    }
    if (home_wanderer_update_hits(moby)) {
        return;
    }
    shown = 1;
    switch (moby->state) {
    case 1:
        if (moby_get_jump_state_pal(moby) == 0) {
            if (is_first(moby)) {
                f32 ground;

                vars->walk_frames = (rand_int_pal(0x64, 0x12C) * 5 + 2) / 6;
                vector_random_speed_pal(&vars->goal, -vars->roam_radius, vars->roam_radius);
                vars->goal = vu0_add_xyz(vars->goal, vars->home);
                ground = collision_ground_height(vars->goal, 0, moby, 0.5f, 32.0f);
                vars->goal = vu0_set_z(vars->goal, vu0_float_x(ground));
            }
            if (vars->f123 == 0) {
                moby_walk_to_pal(moby, vars->goal, vars->walk_speed * 0.020000001f);
                if (((moby_get_motion_vars_pal(moby)->f4 & 4) && moby_get_motion_vars_pal(moby)->fDC == 0.0f &&
                     moby_get_motion_vars_pal(moby)->fD8 == 0.0f) ||
                    vars->walk_frames == 0) {
                    func_00474368(moby, moby->state, -1);
                }
            }
            timer_tick_pal(&vars->walk_frames);
        }
        break;
    case 2:
        if (is_first(moby)) {
            home_wanderer_die(moby);
        }
        return;
    case 3:
        break;
    }
    des_method_set_decrypt_key(moby);
    func_L01_004C6608(moby, shown);
    home_wanderer_update_motion(moby);
}
