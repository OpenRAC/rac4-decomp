/* Not matching yet: BYTES 6/436 (6 words differ) (tools/try_func.py func_L00_0060B928 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 end_color;
    s16 life;
    s16 variant;
    f32 size;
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

extern f32 D_002222C8;
extern u8 *D_00276758[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern s32 func_001633D0(void);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((u64)vu0_bits(w) << 32));
}

/* Spawns a drop that remembers a level half a unit under its start in its velocity's w; fewer of them come while
 * the load factor is high. */
Particle *func_L00_0060B928(vu0_q *position, vu0_q *velocity, s32 color, s32 end_color, f32 size, s32 life,
                            s32 variant) {
    Particle *p;

    if (life == 0) {
        return 0;
    }
    if (0.9f < D_002222C8) {
        if (func_00472560(3) == 0) {
            return 0;
        }
    }
    if (0.95f < D_002222C8) {
        if (func_00472560(2) == 0) {
            return 0;
        }
    }
    if (1.0f < D_002222C8) {
        if (func_00472560(1) == 0) {
            return 0;
        }
    }
    p = func_00490968(0x10);
    if (p != 0) {
        Vars *vars;
        u8 *texture;

        p->position = *position;
        p->color = color;
        p->blend = 0;
        p->size = size;
        p->kind = 0x44;
        p->render = 0x44;
        p->angle = func_001633D0();
        texture = D_00276758[0] + variant;
        if (variant == 3) {
            texture = D_00276758[0];
        }
        vars = &p->vars;
        p->texture = *texture;
        p->life = life;
        vars->life = life;
        vars->size = size;
        vars->color = color;
        vars->end_color = end_color;
        vars->variant = variant;
        p->vars.velocity = *velocity;
        vec_set_w(&p->vars.velocity, ((f32 *)position)[2] - 0.5f);
    }
    return p;
}
