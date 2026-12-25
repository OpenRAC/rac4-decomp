/* Not matching yet: BYTES 90/380 (32 words differ) (tools/try_func.py func_00494FC8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 growth;
    u8 mode;
    u8 pad15;
    s16 spin;
    s32 first;
    s32 second;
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

extern u8 *D_00270B14[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns a particle that goes from one size to another and between two colours over its life; the inverse of the life
 * is in its velocity's w. */
Particle *func_00494FC8(vu0_q *position, vu0_q *velocity, s32 life, s32 mode, s32 first, s32 second, s32 texture,
                        f32 start, f32 end, f32 spin) {
    Particle *p = func_00490968(0x7F);

    if (p != 0) {
        Vars *vars;
        f32 change, frames, span;
        s32 angle;

p->position = *position;
p->kind = 0x44;
p->render = 0x48;
p->blend = 0;
p->size = start;
angle = func_00472560(255);
do {
frames = life;
span = (s16)life;
change = end - start;
p->angle = angle;
} while (0);
p->texture = D_00270B14[0][texture];
p->life = life;
vars = &p->vars;
p->vars.velocity = *velocity;
vec_set_w(&p->vars.velocity, 1.0f / span);
vars->growth = change / frames;
vars->first = first;
vars->second = second;
vars->spin = spin * 128.0f;
vars->mode = mode;
    }
    return p;
}
