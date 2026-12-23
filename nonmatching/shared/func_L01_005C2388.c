/* Not matching yet: BYTES 35/388 (18 words differ) (tools/try_func.py func_L01_005C2388 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 turned;
    s32 spin;
    f32 growth;
    f32 rise;
    s32 color;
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

extern u8 *D_0029898C[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);

/* Spawns a small cloud at a jittered position, spinning one way or the other. */
Particle *func_L01_005C2388(vu0_q *position, s32 spin, s32 color, f32 jitter, f32 low, f32 high, f32 rise, f32 size) {
    Particle *p = func_00490968(0xD);

    if (p != 0) {
        Vars *vars;
        f32 x, y, z;

        p->position = *position;
        p->kind = 0x44;
        p->render = 0x48;
        p->size = size;
        p->color = color;
        p->blend = 0;
        p->angle = 0;
        p->texture = *D_0029898C[0];
        vars = &p->vars;
        x = func_00472630(0.0f, jitter);
        y = func_00472630(0.0f, jitter);
        z = func_00472630(0.0f, jitter);
        p->position = vu0_add_xyz(p->position, vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), vu0_bits(0.0f))));
        p->life = 10;
        vars->turned = 0;
        if (func_00472560(2)) {
            vars->spin = spin;
        } else {
            vars->spin = -spin;
        }
        vars->color = color & 0xFFFFFF;
        vars->growth = func_004725D8(low, high);
        vars->rise = rise;
    }
    return p;
}
