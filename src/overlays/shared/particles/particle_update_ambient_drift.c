/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q velocity;
    s32 max_alpha;
    s32 timed;
} AmbientVars;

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
    AmbientVars drift;
} Particle;

typedef struct {
    vu0_q f0;
    vu0_q f10;
} Sway;

extern vu0_q camera_position_l00_menu;
extern s32 particle_ambient_drift_velocity[2];
extern Sway camera_basis;
extern s32 ambient_particle_count;
extern s32 game_frame_count;
extern s32 timer_tick_short(s16 *);
extern f32 math_sin(f32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void particle_free(Particle *);

/* The sum of two vectors. */
static __inline__ void vecAdd(vu0_q *out, vu0_q *a, vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* A vector plus a share of the sway. */
static __inline__ void addScaled(vu0_q *out, vu0_q *a, Sway *b, f32 k) {
    vu0_q v = *a;

    *out = vu0_add_xyz(vu0_scale_xyz(b->f10, vu0_float_x(k)), v);
}

/* Whether a particle is far below the camera or its timer has ended. */
static __inline__ s32 shouldFade(Particle *p, AmbientVars *d, const vu0_q *cam) {
    s32 end = 0;
    if (vu0_lane_z(p->position) - vu0_lane_z(*cam) < -7.0f || (d->timed != 0 && timer_tick_short(&p->life))) {
        end = 1;
    }
    return (u8)end;
}

/* Update of a drifting particle: it fades in, fades out once it is seven below the camera or its timer ends,
 * then frees itself and lowers the shared count. Without a timer it also sways. */
void particle_update_ambient_drift(Particle *p) {
    AmbientVars *vars = &p->drift;
    s32 alpha;
    s32 color;
    f32 height;

    if (shouldFade(p, vars, &camera_position_l00_menu)) {
        alpha = vars->max_alpha - 1;
        vars->max_alpha = alpha;
        if (alpha <= 0) {
            particle_free(p);
            ambient_particle_count--;
            return;
        }
        p->color = (p->color & 0xFFFFFF) + (alpha << 24);
    } else {
        color = p->color;
        if ((color >> 24) < vars->max_alpha) {
            p->color = color + 0x1000000;
        }
    }
    if (((s32)p & 0x80) == 0) {
        p->angle += 2;
    } else {
        p->angle -= 2;
    }
    vecAdd(&p->position, &p->position, &vars->velocity);
    vecAdd(&p->position, &p->position, (vu0_q *)particle_ambient_drift_velocity);
    platform_carry_point(&p->position, &p->position, 0);
    if (vars->timed == 0) {
        height = math_sin((f32)(game_frame_count & (p->life - 1)) / (f32)p->life * 6.2831855f);
        addScaled(&p->position, &p->position, &camera_basis, height * 0.016666668f);
    }
}
