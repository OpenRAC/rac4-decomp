/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q velocity;
    s32 colorStart;
    s32 colorEnd;
    s16 lifeStart;
    s16 sheds;
    f32 size;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 game_frame_count;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 particle_color_mix(s32, s32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void *particle_spawn_trailing_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();

    v = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(v, ones), saved));
}

/* Shrinks a trailing spark and fades its colour, moves it under gravity, and either sheds a smaller spark on odd
 * frames or damps its velocity. */
void particle_update_trailing_spark(Particle *p) {
    vu0_q random;
    Vars *vars = &p->vars;
    f32 inverse;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    inverse = 1.0f / vars->lifeStart;
    p->size = p->life * vars->size * inverse;
    p->color = particle_color_mix(vars->colorEnd, vars->colorStart, p->life * inverse);
    {
        p->position = vu0_add_xyz(p->position, vars->velocity);
        vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3ABCBE63));
    }
    if (vars->sheds && (game_frame_count & 1)) {
        f32 x, y, z, len;
        x = rand_range_pal(-1.0f, 1.0f);
        y = rand_range_pal(-1.0f, 1.0f);
        z = rand_range_pal(-1.0f, 1.0f);
        random = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        len = length_of(vars->velocity);
        len *= rand_range_pal(0.21f, 0.25f);
        random = vu0_resize_at(&random, len);
        random = vu0_add_xyz(random, vars->velocity);
        len = rand_range_pal(0.75f, 0.95f);
        random = vu0_scale_xyz(random, vu0_float_x(len));
        particle_spawn_trailing_spark(&p->position, &random, p->color, vars->colorEnd, (rand_int_pal(15, 20) * 5 + 2) / 6, 0, p->size);
    } else {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F75C28F));
    }
}
