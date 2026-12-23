/* Not matching yet: BYTES 65/292 (24 words differ) (tools/try_func.py func_00494B40 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q tail;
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

extern u8 *D_00270AD4[];
extern Particle *func_00490968(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((u64)vu0_word(w) << 32));
}

/* v with 1 in its w lane. */
static __inline__ vu0_q vu0_set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Spawns a ray from head to tail for life frames: white at scale 1, else blue, its half width in the head's w. */
Particle *func_00494B40(vu0_q *head, vu0_q *tail, s32 life, f32 scale) {
    Particle *p = func_00490968(0x6F);

    if (p != 0) {
        if (scale != 1.0f) {
            p->color = 0x64FF2020;
        } else {
            p->color = 0x64FFFFFF;
        }
        p->kind = 0x22;
        p->render = 0x48;
        p->blend = 3;
        *(s32 *)&p->size = p->color;
        p->texture = *D_00270AD4[0];
        p->vars.tail = *tail;
        vec_set_w(&p->vars.tail, scale);
        p->position = *head;
        vec_set_w(&p->position, scale * 0.013f);
        p->life = life;
        p->vars.f0 = vu0_set_w1(p->vars.f0);
        p->angle = (u8)p->life - 15;
    }
    return p;
}
