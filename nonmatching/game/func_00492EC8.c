/* Not matching yet: BYTES 41/368 (12 words differ) (tools/try_func.py func_00492EC8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    f32 velocity[3];
    f32 gravity;
    u8 spin_step;
    u8 rgb[3];
    f32 size_step;
    f32 drag;
    s16 life_start;
    s16 alpha_start;
} Vars;

typedef struct {
    u8 f0;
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

extern u8 *D_002709C8[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((s64)*(s32 *)&w << 32));
}

/* Spawns an ember or spark that fades to nothing over its life, grows a set step a frame, keeps drag of its velocity
 * and falls by gravity. */
Particle *func_00492EC8(vu0_q *position, vu0_q *velocity, s32 life, s32 alpha, s32 rgb, s32 spin_step, f32 size,
                        f32 size_step, f32 drag, f32 gravity, f32 w) {
    Particle *p = func_00490968(0x2C);

    if (p != 0) {
        Vars *vars;

        p->position = *position;
        vec_set_w(&p->position, w);
        p->size = size;
        p->blend = 0;
        p->color = (alpha << 24) | rgb;
        p->kind = 0x44;
        p->render = 0x48;
        p->angle = func_00472560(0xFF);
        p->texture = *D_002709C8[0];
        p->life = life;
        vars = &p->vars;
        vec_unpack(vars->velocity, *velocity);
        vars->spin_step = spin_step;
        vars->size_step = size_step;
        vars->drag = drag;
        vars->rgb[0] = rgb;
        vars->rgb[1] = rgb >> 8;
        vars->rgb[2] = rgb >> 16;
        vars->life_start = life;
        vars->alpha_start = alpha;
        vars->gravity = gravity;
    }
    return p;
}
