/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 gravity;
    f32 growth;
    u8 alpha;
    u8 spin;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 rand_below(s32);
extern void particle_spawn_drifting_puff(vu0_q *, f32, f32, s32, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Drifts and falls while fading, ripples sometimes when it dies, and counts a surface hit in position.w. */
void func_L00_00619770(Particle *p) {
    Motion *motion;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        if (rand_below(10) == 1) {
            particle_spawn_drifting_puff(&p->position, 0.4f, 31500.001953125f, 0, -1);
        }
    } else {
        motion = &p->motion;
        p->color = (p->color & 0xFFFFFF) | (((p->color >> 24) + motion->alpha) << 24);
        { vu0_q pos = p->position; pos = vu0_add_xyz(pos, join(vu0_load_pair(motion->vx, motion->vy), vu0_load_pair(motion->vz, 0))); p->position = pos; }
        platform_carry_point(&p->position, &p->position, 0);
        motion->vz -= motion->gravity;
        if (((f32 *)&p->position)[3] != 0.0f) {
            if (((f32 *)&p->position)[3] == 2.0f) {
                platform_carry_point(&p->position, &p->position, 0);
            }
            p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
        }
        p->angle += motion->spin;
        p->size += motion->growth;
    }
}
