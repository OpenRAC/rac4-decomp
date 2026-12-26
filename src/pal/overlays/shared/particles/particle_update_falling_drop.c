/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    f32 f[4];
} Gravity;

typedef struct {
    vu0_q velocity;
    u32 end_color;
    u32 color;
    s16 length;
    s16 kind;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern Gravity falling_drop_gravity;
extern f32 D_L00_002223C8;
extern vu0_q D_L00_0022CAC0[];
extern s32 timer_tick_short(s16 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void particle_free(Particle *);
extern u32 particle_color_mix(u32, u32, f32);
extern void particle_spawn_falling_drop_level(vu0_q *, vu0_q *, s32, s32, f32, s32, s32);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q sum, root;
    vu0_q saved[2];

    sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Moves and falls by its kind's gravity while its colour goes from one to the other, fading at the end of its life and
 * near the camera. Frees itself below its floor; there kind 1 leaves a wide flat puff that spreads level. */
void particle_update_falling_drop(Particle *p) {
    Gravity gravity;
    Vars *vars = &p->vars;
    s32 alpha, color, end, life, below;
    f32 distance, size, floor;
    vu0_q velocity;
    vu0_q *position;

    gravity = falling_drop_gravity;
    if (vars->kind == 3 && D_L00_002223C8 > 0.95f) {
        timer_tick_short(&p->life);
    }
    if (timer_tick_short(&p->life)) {
        goto destroy;
    }
    p->color = particle_color_mix(vars->color, vars->end_color, (f32)p->life / (f32)vars->length);
    alpha = (s32)p->color >> 24;
    distance = length(vu0_sub_xyz(p->position, D_L00_0022CAC0[0]));
    if (p->life < 5) {
        alpha = alpha * p->life / 5;
    }
    if (distance < 4.0f) {
        goto destroy;
    }
    if (distance < 8.0f) {
        alpha = (s32)((f32)alpha * (distance - 4.0f) * 0.25f);
    }
    p->color = (alpha << 24) | (p->color & 0xFFFFFF);
    position = &p->position;
    p->position = vu0_add_xyz(p->position, vars->velocity);
    velocity = vu0_sub_z(vars->velocity, vu0_load_x(gravity.f[vars->kind]));
    vars->velocity = velocity;
    floor = vec_w(velocity);
    below = vu0_lane_z(p->position) < floor;
    if ((u8)below) {
        if (vars->kind == 1) {
            color = particle_color_mix(0x7F000000, 0x7F182030, rand_range_pal(0.25f, 1.0f));
            end = particle_color_mix(0, 0x5F5F5F, rand_range_pal(0.5f, 1.0f));
            vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0));
            size = rand_range_pal(200000.0f, 300000.0f);
            life = rand_int_pal(75, 125);
            particle_spawn_falling_drop_level(position, &vars->velocity, color, end, size, life, 3);
        }
        goto destroy;
    }
    goto moved;
destroy:
    particle_free(p);
    return;
moved:
    p->angle++;
}
