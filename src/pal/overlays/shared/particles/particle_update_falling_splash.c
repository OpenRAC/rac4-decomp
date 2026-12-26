/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    s32 start;
    s32 end;
    s16 life;
    u8 mode;
} Spark;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Spark spark;
} Particle;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 padC[4];
    vu0_q f10;
} SplashSmokeData;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[5];
    u8 f9;
    union {
        s16 s;
        u8 b;
    } fA;
    u8 padC[0x14];
    SplashSmokeData f20;
} SplashSmokeParticle;

extern vu0_q coll_hit_point[];
extern struct { s32 v; } D_L00_0021E788;
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_signed_pal(f32, f32);
extern void particle_spawn_drifting_puff_pal(vu0_q *, f32, f32, s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern SplashSmokeParticle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern s32 vector_any_component_below(vu0_q, f32);
extern void particle_free(Particle *);

/* Update of a falling spark particle: it falls while its colour fades; where its path hits something it stops,
 * grows, brightens its colour and makes a ripple or five smoke puffs. Freed when its life or size runs out. */
void particle_update_falling_splash(Particle *p) {
    Spark *vars;
    vu0_q next;
    s32 hit;

    if (p == 0) {
        return;
    }
    vars = &p->spark;
    platform_carry_point(&p->position, &p->position, 0);
    p->size += -120.00001f;
    {
        vu0_q velocity = vars->velocity;

        next = vu0_add_xyz(p->position, velocity);
    }
    hit = coll_test_line(&p->position, &next, 2, 0, 0) != 0;
    {
        f32 t;
        t = (f32)p->life / (f32)vars->life;
        p->color = color_mix_pal(vars->start, vars->end, 1.0f - t);
    }
    if (((f32 *)&vars->velocity)[0] != 0.0f || ((f32 *)&vars->velocity)[1] != 0.0f || ((f32 *)&vars->velocity)[2] != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max_channel;
            f32 scale;
            s32 color;
            p->position = coll_hit_point[0];
            qzero(&vars->velocity);
            color = p->color;
            p->size += p->size;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = *(u8 *)&p->color;
            if (g < r) {
                max_channel = b < r ? r : b;
            } else {
                max_channel = b < g ? g : b;
            }
            scale = 255.0f / (f32)max_channel;
            vars->start = (alpha << 24) | ((s32)((f32)(s32)b * scale) << 16) | ((s32)((f32)(s32)g * scale) << 8) |
                       (s32)((f32)(s32)r * scale);
            vars->life = p->life;
            switch (vars->mode) {
            case 0:
                break;
            case 1: {
                vu0_q spawn;
                vu0_q *pos = &spawn;
                f32 size;
                spawn = p->position;
                spawn = vu0_add_z(spawn, vu0_const_x(0x3C23D70A));
                size = rand_range_pal(0.01f, 0.15f);
                particle_spawn_drifting_puff_pal(pos, size, 5250.0f, 0, ((rand_below_pal(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_q spawn, puff;
                vu0_q *pos = &spawn;
                vu0_q *vel = &puff;
                s32 i, spin;
                SplashSmokeParticle *q;
                f32 speed, size;
                spawn = p->position;
                spawn = vu0_add_z(spawn, vu0_const_x(0x3CA3D70A));
                for (i = 0; i < 5; i++) {
                    speed = rand_range_pal(0.1f, 0.2f);
                    puff = vu0_scale_xyz(gravity_get_direction(p->position, 1), vu0_float_x(-(speed * 0.020000001f)));
                    spin = rand_range_signed_pal(1.0f, 2.0f);
                    size = rand_range_pal(0.15f, 0.25f) * 210000.0f;
                    q = particle_spawn_drifting_smoke(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (q) {
                        SplashSmokeData *e = &q->f20;
                        q->f3 = 0x44;
                        q->fA.s = 75;
                        q->f9 = 0x44;
                        q->f20.f10 = vu0_set_w(q->f20.f10, vu0_w_bits(0x40800000));
                        e->f4 = 3;
                        e->fA = 48;
                        e->fB = q->fA.b;
                    }
                }
                break;
            }
            }
        } else {
            p->position = next;
            if (D_L00_0021E788.v) {
                vu0_q dir, step;
                f32 accel;

                step = dir = gravity_get_direction(p->position, 0);
                accel = ((f32 *)&vars->velocity)[3];
                if (accel != 0.0f) {
                    dir = vu0_from_quad(vu0_float_x(-accel));
                    step = vu0_scale_xyz(step, dir);
                    vars->velocity = vu0_add_xyz(vars->velocity, step);
                } else {
                    dir = vu0_scale_xyz(dir, vu0_const_x(0x3C14A2BA));
                    vars->velocity = vu0_add_xyz(vars->velocity, dir);
                }
            } else {
                f32 accel = ((f32 *)&vars->velocity)[3];
                if (accel != 0.0f) {
                    ((f32 *)&vars->velocity)[2] += accel;
                } else {
                    ((f32 *)&vars->velocity)[2] += -0.009072f;
                }
            }
        }
    }
    if (timer_tick_short(&p->life) || p->size < 0.0f || vector_any_component_below(next, 0.01f)) {
        particle_free(p);
    } else {
        p->angle--;
    }
}
