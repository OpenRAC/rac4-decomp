/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 end_size;
    f32 start_size;
    s16 full_life;
    u8 spin;
    u8 alpha;
    f32 velocity[3];
    s32 delay;
    s16 f1C;
    s16 grow_frames;
} DelayedGrowVars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    DelayedGrowVars vars;
} Particle;

extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether a position lies outside 2..1021 on any axis. */
static __inline__ s32 outside(vu0_q v) {
    s32 out = 0;
    f32 lane = vec_x(v);

    if (lane < 2.0f || lane > 1021.0f) {
        out = 1;
    } else {
        lane = vec_y(v);
        if (lane < 2.0f || lane > 1021.0f) {
            out = 1;
        } else {
            lane = vec_z(v);
            if (lane < 2.0f || lane > 1021.0f) {
                out = 1;
            }
        }
    }
    return out & 0xFF;
}

/* After its delay grows to the middle size at half alpha, then on to the end size while it fades out, moving all the
 * time; frees itself outside the world or at the end of its life. */
void particle_update_delayed_two_stage_grow(Particle *p) {
    DelayedGrowVars *vars = &p->vars;
    f32 zero;

    p->angle += vars->spin;
    if (timer_tick(&vars->delay)) {
        s32 age = vars->full_life - p->life;
        s32 alpha;
        f32 blend;
        f32 *velocity;
        vu0_q position;

        if (age < vars->grow_frames) {
            f32 start_size;
            s32 half_alpha;
            u8 start_alpha;

            blend = (f32)age / 5.0f;
            start_size = vars->start_size;
            p->size = start_size + ((vars->end_size + start_size) * 0.5f - start_size) * blend;
            half_alpha = vars->alpha >> 1;
            start_alpha = vars->alpha;
            alpha = (s32)((f32)start_alpha + (f32)(half_alpha - start_alpha) * blend);
        } else {
            blend = (f32)p->life / (f32)(vars->full_life - 6);
            p->size = vars->end_size + ((vars->end_size + vars->start_size) * 0.5f - vars->end_size) * blend;
            alpha = (s32)((f32)(vars->alpha >> 1) * blend + 0.0f);
        }
        p->color = (alpha << 24) | (p->color & 0xFFFFFF);
        velocity = vars->velocity;
        position = vu0_add_xyz(p->position, join(vu0_load_pair(velocity[0], velocity[1]), vu0_load_pair(velocity[2], 0)));
        p->position = position;
        if (outside(position) || timer_tick_short(&p->life)) {
            particle_free(p);
            return;
        }
    }
    zero = 0.0f;
    if (((f32 *)&p->position)[3] != zero) {
        if (((f32 *)&p->position)[3] == 2.0f) {
            platform_carry_point(&p->position, &p->position, 0);
        }
        p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
    }
}
