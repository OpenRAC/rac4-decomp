/* Not matching yet: BYTES 63/436 (21 words differ) (tools/try_func.py func_004932F0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    f32 start_size;
    f32 end_size;
    s16 life;
    u8 mode;
    u8 alpha;
    f32 velocity[3];
    f32 spin;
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

extern u8 *D_002709EC[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);

/* A quadword whose x lane is a constant float's word. */
#define vu0_const_x(word)                                 \
    __extension__({                                       \
        vu0_q x_;                                         \
        __asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
        x_;                                               \
    })

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((u64)vu0_bits(w) << 32));
}

/* Spawns a flat ring a little above position that grows from one size to another, turned by turn_mode; count is in its
 * position's w. */
Particle *func_004932F0(vu0_q *position, s32 life, s32 color, s32 turn_mode, s32 mode, vu0_q velocity, s32 count,
                        f32 start_size, f32 end_size, f32 spin) {
    Particle *p = func_00490968(0x35);

    if (p != 0) {
        Vars *vars = &p->vars;

        p->color = color;
        p->position = *position;
        p->position = vu0_add_z(p->position, vu0_const_x(0x3D4CCCCD));
        vec_set_w(&p->position, (f32)count);
        p->render = 0x48;
        p->kind = 0x20;
        p->blend = 0;
        p->texture = *D_002709EC[0];
        p->life = life;
        p->size = start_size * 210000.0f;
        if (turn_mode == 0) {
            p->angle = 0;
        } else if (turn_mode == 1) {
            p->angle = 0x20;
        } else {
            p->angle = func_00472560(255);
        }
        vars->start_size = p->size;
        vars->life = life;
        vars->end_size = end_size * 210000.0f;
        vars->mode = mode;
        vars->alpha = color >> 24;
        vars->spin = spin;
        vec_unpack(vars->velocity, velocity);
    }
    return p;
}
