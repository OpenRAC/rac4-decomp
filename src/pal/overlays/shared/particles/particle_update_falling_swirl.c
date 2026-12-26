/* cflags: -O2 -G8 -fopt-stack -ffast-math @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    f32 max_size;
    f32 floor_z;
    f32 angle;
    f32 turn;
    f32 sway;
} SwirlVars;
typedef union {
    vu0_q q;
    f32 f[4];
} Vec;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    Vec position;
    SwirlVars state;
} Particle;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 rand_below_pal(s32);
extern void func_00476080(f32 *, f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern f32 camera_yaw[];

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}
static __inline__ vu0_q circle(f32 angle, f32 radius) {
    struct {
        f32 x, y;
    } pair;
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(pair.y * radius, pair.x * radius), vu0_pair_const(0, 0));
}

/* Falls, drifts and swirls a particle, fading it out near the end; frees itself when its timer ends. */
void particle_update_falling_swirl(Particle *p)
{
    SwirlVars *vars = &p->state;

    if (timer_tick_short(&p->life) != 0) {
        particle_free(p);
    } else {
        vu0_q step, xy;
        f32 sway, turn;

        if (below(vars->floor_z, vu0_lane_z(p->position.q))) {
            vars->velocity_z = 0.0f;
            p->life = p->life > 10 ? 10 : p->life;
        }
        if (below(vars->floor_z, vu0_lane_z(p->position.q) + 1.04f)) {
            if (rand_below_pal(20) == 0) {
                p->life = p->life > 10 ? 10 : p->life;
            }
        }
        if (p->life < 12) {
            u32 color = p->color;

            p->color = (((s32)(color >> 24) * p->life / 12) << 24) | (color & 0xFFFFFF);
        }
        p->size += 1008.0001f;
        p->size = p->size > vars->max_size ? vars->max_size : p->size;
        xy = vu0_load_xy(vars->velocity_x, vars->velocity_y);
        step = vu0_join(xy, vu0_load_z(vars->velocity_z));
        step = vu0_resize_xy(&step, length_xy(step) * 0.96400005f);
        p->position.q = vu0_add_xyz(p->position.q, step);
        {
            f32 speed;

            func_00476080(&speed, 0.026f, 0.002f);
            vars->velocity_z = speed;
            step = vu0_set_z(step, vu0_float_x(speed));
        }
        vars->velocity_x = vec_x(step);
        vars->velocity_y = vec_y(step);
        vars->angle = angle_add_pal(vars->angle, vars->turn);
        turn = angle_add_pal(camera_yaw[0], 1.5707964f);
        sway = math_sin(vars->angle) * vars->sway;
        step = vu0_set_xyz(step, circle(turn, sway));
        p->position.q = vu0_add_xyz(p->position.q, step);
    }
}
