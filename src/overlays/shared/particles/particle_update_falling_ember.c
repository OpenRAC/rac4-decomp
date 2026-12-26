/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q velocity;
    u32 color0;
    u32 color1;
    s16 life;
    s16 sheds;
    f32 size;
} Vars;

typedef struct {
    u8 type, flags, texture, blend_mode;
    u32 color;
    u8 angle, f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 D_0021E708[];
extern s32 game_frame_count;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 particle_color_mix(u32, u32, f32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_falling_spark(vu0_q *, vu0_q *, u32, u32, s32, s32, u8, u8, s32, f32);

/* Length of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q product = vu0_mul(v, v);
    vu0_q sum = vu0_sum_slot_xyz(product, ones, &saved[0]);
    vu0_q root;

    root = vu0_sqrt_fence_x(sum, &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

/* Fades and falls, follows a moving surface, and throws off a small puff on odd frames or loses speed. */
void particle_update_falling_ember(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q *position;
    f32 none;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    p->size = (f32)p->life * vars->size / (f32)vars->life;
    p->color = particle_color_mix(vars->color1, vars->color0, (f32)p->life / (f32)vars->life);
    p->position = vu0_add_xyz(p->position, vars->velocity);

    if (D_0021E708[0]) {
        vu0_q down = gravity_get_direction(p->position, 0);
        vars->velocity = vu0_add_xyz(vars->velocity, vu0_scale_xyz(down, vu0_float_x(vec_w(vars->velocity))));
    } else {
        vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_w(vars->velocity)));
    }
    position = &p->position;
    none = 0.0f;
    if (((f32 *)&p->position)[3] != none) {
        if (((f32 *)&p->position)[3] == 2.0f) {
            platform_carry_point(position, position, 0);
        }
        p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
    }
    if (vars->sheds && (game_frame_count & 1)) {
        vu0_q velocity;
        f32 x, y, z, length, factor;
        x = rand_range(-1.0f, 1.0f);
        y = rand_range(-1.0f, 1.0f);
        z = rand_range(-1.0f, 1.0f);
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        length = length_xyz(vars->velocity);
        length *= rand_range(0.15f, 0.25f);
        velocity = vu0_resize_copy(velocity, length);
        velocity = vu0_add_xyz(velocity, vars->velocity);
        factor = rand_range(0.75f, 0.95f);
        velocity = vu0_scale_xyz(velocity, vu0_float_x(factor));
        {
            s32 count = rand_int(15, 30);
            f32 state = ((f32 *)&p->position)[3];
            u8 f2 = p->texture;

            /* FAKEMATCH: both arms are the same and the test leaves no code; it ends the basic block there, and the scheduler does not move loads across it, as on the disc */
            if (count > 0) {
                particle_spawn_falling_spark(position, &velocity, p->color, vars->color1, count, 0, f2, p->blend_mode, (s32)state, p->size);
            } else {
                particle_spawn_falling_spark(position, &velocity, p->color, vars->color1, count, 0, f2, p->blend_mode, (s32)state, p->size);
            }
        }
    } else {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F75C28F));
    }
}
