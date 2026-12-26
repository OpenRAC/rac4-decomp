/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    f32 gravity;
    f32 inverse_duration;
    f32 floor_z;
    f32 pad18;
    u8 state;
    u8 puff;
} DebrisVars;

typedef struct {
    u8 type, blend, texture, render;
    u32 color;
    u8 angle, kind;
    s16 life;
    u32 color2;
    vu0_q position;
    DebrisVars vars;
} Particle;

extern vu0_q D_L00_0022CAC0;
extern u8 *debris_particle_textures[];
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern u32 color_mix_pal(u32, u32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ void offset(vu0_q *dst, f32 x, f32 y) {
    *dst = vu0_add_xyz(*dst, vu0_pack(vu0_xy_floats(x, y), vu0_zw_const(0x3DCCCCCD)));
}

static __inline__ void flat_velocity(vu0_q *dst, f32 angle, f32 *pair) {
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0] * 0.040000003f;
    c = pair[1] * 0.040000003f;
    *dst = copy_xyz(*dst, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}

/* 60 Hz frame count in 50 Hz frames, rounded. */
static __inline__ s32 frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* A piece of debris: changes colour, then drifts down to its floor making one puff, fades out and is freed. */
void particle_update_debris_grey(Particle *particle) {
    DebrisVars *vars = &particle->vars;
    f32 scratch[4];
    vu0_q position, velocity;
    vu0_q velocity_q;
    u8 *puff;
    f32 heading, angle, offset_x, offset_y;
    s32 life, spin;

    platform_carry_point(&particle->position, &particle->position, 0);
    if (vars->state == 0) {
        particle->color = color_mix_pal(0x7F232323, 0x7F373737, (f32)particle->life * vars->inverse_duration);
    } else if (vars->state == 1) {
        if (below(vars->floor_z, vec_z(particle->position))) {
            velocity_q = *(vu0_q *)&vars->velocity_x;
            particle->position = vu0_add_xyz(particle->position, velocity_q);
            velocity_q = vu0_sub_z(velocity_q, vu0_float_x(vec_w(velocity_q)));
            *(vu0_q *)&vars->velocity_x = velocity_q;
        } else if (vars->puff) {
            heading = math_atan2_pal(vec_x(particle->position) - vec_x(D_L00_0022CAC0), vec_y(particle->position) - vec_y(D_L00_0022CAC0));
            rand_range_signed_pal(1.0f, 2.0f);
            position = particle->position;
            offset_x = rand_range_signed_pal(0.0f, 0.15f);
            offset_y = rand_range_signed_pal(0.0f, 0.15f);
            offset(&position, offset_x, offset_y);
            angle = angle_add_pal(heading, rand_range_signed_pal(0.0f, -6.2831855f));
            flat_velocity(&velocity, angle, scratch);
            life = frames(rand_int_pal(10, 30));
            spin = rand_int_pal(-2, -4);
            puff = func_L00_0061AB40(&position, &velocity, life, 0x202020, spin, 127, 0, 0, 189000.0f, 84000.0f, 0.0f);
            if (puff) {
                puff[2] = debris_particle_textures[0][0];
                puff[3] = rand_below_pal(6) ? 72 : 68;
            }
            vars->puff = 0;
        }
    } else if (vars->state == 2) {
        particle->color = color_mix_pal(0x232323, 0x7F232323, (f32)particle->life * vars->inverse_duration);
    }
    if (timer_tick_short(&particle->life) && vars->state == 0) {
        vars->state = 1;
        particle->life = 250;
    } else if (timer_tick_short(&particle->life) && vars->state == 1) {
        vars->state = 2;
        particle->life = 125;
        vars->inverse_duration = 1.0f / 125;
    } else if (timer_tick_short(&particle->life) && vars->state == 2) {
        particle_free(particle);
    }
}
