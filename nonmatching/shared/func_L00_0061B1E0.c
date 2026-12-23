/* Not matching yet: BYTES 73/372 (21 words differ) (tools/try_func.py func_L00_0061B1E0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 owner;
    f32 size;
    f32 speed;
    s8 alpha;
    u8 mode;
    u8 flag;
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

extern u8 *D_00276908[];
extern s32 func_00472560(s32);
extern Particle *func_00490968(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((s64)*(s32 *)&w << 32));
}

/* Spawns a puff of an owner at position moving at velocity, with its colour, life, texture, size and speed. */
Particle *func_L00_0061B1E0(s32 owner, vu0_q *position, vu0_q *velocity, s32 color, s32 life, u8 flag, u8 mode,
                            u8 texture, f32 width, f32 size, f32 speed) {
    Particle *p = func_00490968(0x7C);

    if (p != 0) {
        Vars *vars;

        p->kind = 0x44;
        p->render = 0x48;
        p->blend = 0;
        p->angle = func_00472560(0x100);
        p->size = size;
        p->position = *position;
        p->color = color;
        p->texture = D_00276908[0][texture]; 
        vec_set_w(&p->position, 1.0f / (f32)life);
        p->life = life;
        vars = &p->vars;
        vars->owner = owner;
        vars->velocity = *velocity;
        vec_set_w(&vars->velocity, width);
        vars->size = size;
        vars->speed = speed;
        vars->alpha = color >> 24;
        vars->flag = flag;
        vars->mode = mode;
    }
    return p;
}
