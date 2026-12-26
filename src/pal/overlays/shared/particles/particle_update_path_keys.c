/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u32 *colors;
    s16 *sizes;
    s16 *times;
    s16 last;
    u16 padE;
    u16 life;
    f32 damping;
} Path;

typedef struct {
    vu0_q velocity;
    Path *path;
    s16 step;
    u8 pad16[2];
    u8 spin;
} Vars;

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
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 particle_color_mix(u32, u32, f32);

/* *out = *in times a factor. */
static __inline__ void vec_scale(vu0_q *out, vu0_q *in, s32 factor) {
    vu0_q scale = vu0_scalar(factor);
    *out = vu0_scale_xyz(*in, scale);
}

/* Moves by a damped velocity, spins, and follows its path's keys: the colour and the size go from one key to the
 * next by the time since the spawn. Frees itself at the end of its life. */
void particle_update_path_keys(Particle *p) {
    Vars *vars = &p->vars;
    Path *path = vars->path;
    s32 time;
    f32 t;

    p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_float_x((path->damping - 1.0f) * 1.2f + 1.0f));
    p->position = vu0_add_xyz(p->position, p->vars.velocity);
    p->angle += vars->spin;
    time = (s16)(path->life - p->life);
    if (path->times[vars->step + 1] < time && vars->step < path->last) {
        vars->step = (u16)vars->step + 1;
    }
    t = (f32)(time - path->times[vars->step]) / (f32)(path->times[vars->step + 1] - path->times[vars->step]);
    p->color = particle_color_mix(path->colors[vars->step], path->colors[vars->step + 1], t);
    p->size = ((f32)path->sizes[vars->step] + t * (f32)(path->sizes[vars->step + 1] - path->sizes[vars->step])) * 1000.0f;
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
