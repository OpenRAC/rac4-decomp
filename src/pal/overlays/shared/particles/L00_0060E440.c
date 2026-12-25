/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q velocity;
    u32 color0;
    u32 color1;
    s16 life;
    s16 sheds;
    f32 size;
} Vars;

typedef struct {
    u8 f0, f1, f2, f3;
    u32 color;
    u8 f8, f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 D_0021EEA8[];
extern s32 game_frame_count;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 func_L01_005981F8(u32, u32, f32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern void func_00492AC8(vu0_q *, vu0_q *, u32, u32, s32, s32, u8, u8, s32, f32);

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
void func_L00_0060E440(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q *position;
    f32 none;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    p->size = (f32)p->life * vars->size / (f32)vars->life;
    p->color = func_L01_005981F8(vars->color1, vars->color0, (f32)p->life / (f32)vars->life);
    p->position = vu0_add_xyz(p->position, vars->velocity);

    if (D_0021EEA8[0]) {
        vu0_q down = func_0047B5F8(p->position, 0);
        vars->velocity = vu0_add_xyz(vars->velocity, vu0_scale_xyz(down, vu0_float_x(vec_w(vars->velocity))));
    } else {
        vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_w(vars->velocity)));
    }
    position = &p->position;
    none = 0.0f;
    if (((f32 *)&p->position)[3] != none) {
        if (((f32 *)&p->position)[3] == 2.0f) {
            func_004EEDC8__pal(position, position, 0);
        }
        p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
    }
    if (vars->sheds && (game_frame_count & 1)) {
        vu0_q velocity;
        f32 x, y, z, length, factor;
        x = func_00472EB8(-1.0f, 1.0f);
        y = func_00472EB8(-1.0f, 1.0f);
        z = func_00472EB8(-1.0f, 1.0f);
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        length = length_xyz(vars->velocity);
        length *= func_00472EB8(0.15f, 0.25f);
        velocity = vu0_resize_copy(velocity, length);
        velocity = vu0_add_xyz(velocity, vars->velocity);
        factor = func_00472EB8(0.75f, 0.95f);
        velocity = vu0_scale_xyz(velocity, vu0_float_x(factor));
        {
            s32 count = (func_00472E70(15, 30) * 5 + 2) / 6;

            func_00492AC8(position, &velocity, p->color, vars->color1, count, 0, p->f2, p->f3, (s32)vu0_lane_w(p->position), p->size);
        }
    } else {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F75C28F));
    }
}
