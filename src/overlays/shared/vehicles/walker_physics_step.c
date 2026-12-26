/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad0[0x2E0];
    u8 hanging;
} Rider;

typedef struct {
    u8 pad0[8];
    Rider *(*get_rider)(void *);
    u8 padC[0x10];
    f32 (*f1C)(void *);
    u8 pad20[0x20];
    vu0_q *(*get_velocity)(void *);
} Methods;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 support_height;
    f32 ride_height;
    u8 pad1C[2];
    u8 f1E;
    u8 pad1F[0x24];
    u8 f43;
    u8 pad44[8];
    Methods *vehicle_ops;
    u8 pad50[0x260];
    u8 foot_planted[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Model;

typedef struct {
    u8 pad0[0x10];
    vu0_f4 f10;
    u8 f20;
    u8 pad21[3];
    Model *f24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0x1C];
    void *fB8;
} Moby;

extern void walker_update_ground_heights(Moby *, Vars *);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern s32 walker_collide_ground(Moby *, Vars *);
extern void moby_update_bounds(Moby *);
extern void walker_tilt_update(Moby *, Vars *);
extern void moby_hang_on_parent_joint(void *, Moby *, f32);
extern void walker_legs_update(Moby *, Vars *);

/* True when the vertical velocity is negative and the flag at +0x1E is clear. */
static __inline__ s32 is_falling(vu0_q *velocity, Vars *vars) {
    Flag falling;

    falling.f = 0;
    if (vec_z(*velocity) < 0.0f) {
        falling.f = vars->f1E == 0;
    }
    return falling.f;
}

/* One physics step of a walker: when `move` is set it falls or eases to its height and collides,
   then updates the bounding sphere, tilt and legs and tells the rider whether it hangs free. */
void walker_physics_step(Moby *moby, Vars *vars, s32 move) {
    Methods *methods = vars->vehicle_ops;
    Rider *rider = methods->get_rider(moby->fB8);
    vu0_q *velocity = methods->get_velocity(moby->fB8);
    s32 falling;
    s32 i;

    if (move) {
        if (moby->f20 == 3) {
            *velocity = vu0_sub_z(*velocity, vu0_lit_x(0.0055555557f));
            *velocity = vu0_max_z(*velocity, vu0_lit_x(-1.3333334f));
            falling = is_falling(velocity, vars);
            if (falling) {
                for (i = 0; i < 4; i++) {
                    if (vars->foot_planted[i]) {
                        *velocity = vu0_scale_x(*velocity, vu0_lit_x(0.9f));
                        *velocity = vu0_scale_y(*velocity, vu0_lit_x(0.9f));
                        *velocity = vu0_sub_z(*velocity, vu0_float_x(vec_z(*velocity) * 0.045f));
                        break;
                    }
                }
            }
            *(vu0_q *)&moby->f10 = vu0_add_z(*(vu0_q *)&moby->f10, vu0_float_x(vu0_load_f(&((f32 *)velocity)[2])));
        } else {
            f32 step = 0.01f;
            f32 height;

            if (vars->f43) {
                *velocity = vu0_scale_x(*velocity, vu0_lit_x(0.8f));
                *velocity = vu0_scale_y(*velocity, vu0_lit_x(0.8f));
            }
            walker_update_ground_heights(moby, vars);
            height = vars->support_height + vars->ride_height;
            /* FAKEMATCH: this value is never read. Flow deletes the load, but the empty branch round it stays until jump2 and ends a basic block
             * behind the sum: combine cannot write the sum straight into $f12, and the constants of the call stay behind the addition. */
            if (rider != NULL) {
                falling = rider->hanging;
            }
            math_approach_accel(&moby->f10.z, &((f32 *)velocity)[2], height, step, step, 1.3333334f);
        }
        walker_collide_ground(moby, vars);
    }
    moby->f98 = moby->f24->collision;
    moby_update_bounds(moby);
    moby->f98 = 0;
    walker_tilt_update(moby, vars);
    moby_hang_on_parent_joint(moby->fB8, moby, methods->f1C(moby->fB8));
    walker_legs_update(moby, vars);
    if (rider != NULL) {
        rider->hanging = 1;
        for (i = 0; i < 4; i++) {
            if (vars->foot_planted[i]) {
                rider->hanging = 0;
                break;
            }
        }
    }
}
