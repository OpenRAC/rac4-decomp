/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* The two packed velocities, the two colours, the length of each phase and the point it is drawn to. */
typedef struct {
    u32 first;
    u32 second;
    s32 near_color;
    s32 far_color;
    s16 fade_in;
    s16 blend;
    s16 fade_out;
    vu0_q *target;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    u8 padC[4];
    vu0_q pos;
    Vars vars;
} Particle;

typedef struct {
    u8 pad0[0xF0];
    vu0_q fF0;
} Hero;

extern s32 game_frame_count;
extern Hero *local_hero;

extern s32 timer_tick_short(s16 *);
extern s32 color_mix(s32, s32, f32);
extern void vector_pack_bytes(vu0_q, u32 *);
extern vu0_q vector_unpack_scaled_bytes(const u32 *);
extern void particle_free(Particle *);

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* How far two points are apart. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(a, b));
}

/* How much of a range is left after a part of it. */
static __inline__ f32 part_left(f32 part, f32 range) {
    return (range - part) / range;
}

/* One frame of a particle with three phases: it fades in, blends from its first velocity to its second, then fades
 * out. Near the hero it takes on its other colour and is drawn to a point. */
void particle_update_three_phase_velocity_blend(Particle *p) {
    Vars *vars = &p->vars;
    f32 near;

    if (game_frame_count & 1) {
        p->roll++;
    }
    near = distance(p->pos, local_hero->fF0);
    if (near < 5.0f && 0.0f < vec_z(*vars->target)) {
        vu0_q way = vu0_sub_xyz(*vars->target, p->pos);

        if (0.5f < length(way)) {
            way = vu0_resize_at(&way, 0.1f / near);
            p->pos = vu0_add_xyz(p->pos, way);
        } else {
            vector_pack_bytes(vu0_resize_at(&way, 0.005f), &vars->second);
        }
    }
    near = part_left(near - 0.5f, 2.5f);
    near = near < 1.0f ? near : 1.0f;
    near = near > 0.0f ? near : 0.0f;
    p->color = color_mix(vars->near_color, vars->far_color, near);
    if (vars->fade_in != 0) {
        vu0_q step = vector_unpack_scaled_bytes(&vars->first);

        p->pos = vu0_add_xyz(p->pos, step);
        p->color = color_mix(p->color & 0xFFFFFF, p->color, 1.0f - (f32)p->life / (f32)vars->fade_in);
        if (timer_tick_short(&p->life)) {
            vars->fade_in = 0;
            p->life = vars->blend;
        }
    } else if (vars->blend != 0) {
        vu0_q first = vector_unpack_scaled_bytes(&vars->first);
        vu0_q second = vector_unpack_scaled_bytes(&vars->second);

        p->pos = vu0_add_xyz(p->pos, vu0_lerp_xyz(second, first, vu0_float_x((f32)p->life / (f32)vars->blend)));
        if (timer_tick_short(&p->life)) {
            vars->blend = 0;
            p->life = vars->fade_out;
        }
    } else {
        vu0_q step = vector_unpack_scaled_bytes(&vars->second);

        p->pos = vu0_add_xyz(p->pos, step);
        p->color = color_mix(p->color & 0xFFFFFF, p->color, (f32)p->life / (f32)vars->fade_out);
        if (timer_tick_short(&p->life)) {
            particle_free(p);
        }
    }
}
