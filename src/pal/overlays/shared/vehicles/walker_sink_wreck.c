/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 sink_frames;
    u8 pad04[0x24];
    s32 f28;
} Sinking;

typedef struct {
    u8 pad00[0x250];
    vu0_q velocity;
    u8 pad260[0x2C8 - 0x260];
    Sinking sinking;
} Vehicle;

typedef struct {
    u8 pad00[8];
    Vehicle *(*get)(void *);
} VehicleOps;

typedef struct {
    u8 pad00[0x4C];
    VehicleOps *vehicle_ops;
    u8 pad50[0xC8 - 0x50];
    u16 surface[4];
    u8 padD0[0x270 - 0xD0];
    vu0_q feet[4];
    u8 foot_planted[4];
    f32 foot_height[4];
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[8];
    void *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern s32 timer_tick_pal(void *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void walker_spawn_water_splash(Moby *, vu0_q *, s32, s32, s32);
extern void walker_physics_step(Moby *, Vars *, s32);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_foot_above_deep_surface(Vars *, s32, s32 *);
extern void squad_mobys_hide_collision(void *);
extern void squad_mobys_restore_collision(void *);

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void scale_by(vu0_q *v, f32 k) {
    *v = vu0_scale_xyz(*v, vu0_float_x(k));
}

static __inline__ void move_by(vu0_q *v, vu0_q offset) {
    *v = vu0_add_xyz(*v, offset);
}

static __inline__ s32 near_ground(f32 a, f32 b, f32 slack) {
    return a <= b + slack;
}

/* Lets a wrecked walker sink: it tilts slowly, its feet fall to the ground, and splashes come up
   around it. */
void walker_sink_wreck(Moby *moby) {
    vu0_q point;
    s32 surface;
    vu0_q side, front, up;
    Vars *vars = moby->vars;
    f32 rate = 0.030000001f;
    Vehicle *vehicle = vars->vehicle_ops->get(moby->owner);
    s32 i;

    squad_mobys_hide_collision(moby->owner);
    if (vehicle->sinking.sink_frames == 0x96) {
        sound_play_moby_pal(4, 0, moby->owner);
        sound_play_moby_pal(4, 0, moby);
    }
    if (vehicle->sinking.sink_frames >= 0x65 && vehicle->sinking.sink_frames % 5 == 0) {
        vu0_q *basis = moby->basis;

        side = basis[0];
        scale_by(&side, rand_range_pal(-1.5f, 1.5f));
        front = basis[1];
        scale_by(&front, rand_range_pal(-1.5f, 1.5f));
        up = basis[2];
        move_by(&side, front);
        scale_by(&up, rand_range_pal(-3.0f, -2.0f));
        move_by(&side, up);
        point = side;
        walker_spawn_water_splash(moby, &point, 3, rand_int_pal(5, 10), 2);
    }
    moby->angle[0] += 0.002792527f;
    moby->angle[1] += 0.0020943952f;
    euler_basis(moby, moby->angle);
    moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3CF5C290));
    vehicle->sinking.f28 = 0;
    qzero_r(&vehicle->velocity);
    timer_tick_pal(&vehicle->sinking);
    for (i = 0; i < 4; i++) {
        if (walker_foot_above_deep_surface(vars, i, 0)) {
            vars->feet[i] = vu0_sub_z(vars->feet[i], vu0_float_x(rate + rate));
        } else if (vars->foot_planted[i] == 0) {
            u8 hit;
            f32 *ground;

            vars->feet[i] = vu0_sub_z(vars->feet[i], vu0_lit_x(0.16000001f));
            ground = &vars->foot_height[i];
            *ground = walker_ground_height(vars->feet[i], &surface, 1.5f);
            hit = near_ground(vu0_lane_z(vars->feet[i]), *ground, 0.001f);
            if (hit) {
                vars->foot_planted[i] = 1;
                vars->surface[i] = surface;
            } else if (walker_foot_above_deep_surface(vars, i, &surface)) {
                vars->surface[i] = surface;
            }
        }
    }
    walker_physics_step(moby, vars, 0);
    squad_mobys_restore_collision(moby->owner);
}
