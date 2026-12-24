/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 rise;
    s32 f14;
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

extern u8 *D_00276820[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern s32 func_001633D0(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

static __inline__ vu0_q set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}
static __inline__ void set_polar(vu0_q *v, f32 angle, f32 length) {
    f32 r[2];
    f32 s, c;
    s32 vf15;
    vu0_sin_cos(angle, r, vf15);
    s = r[0] * length;
    c = r[1] * length;
    *v = set_xyz(*v, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}
/* Spawns a grey puff drifting level in a random direction. */
Particle *func_L00_00613038(vu0_q *position, s32 color, f32 size, f32 rise) {
    Particle *p = func_00490968(0x42);

    if (p != 0) {
        Vars *vars;
        f32 angle;
        f32 speed;

        p->position = *position;
        p->color = color == -1 ? ((func_00472560(6) + 20) << 24) | 0x808080 : color;
        p->kind = 0x21;
        p->render = 0x48;
        p->blend = 1;
        if (func_00472560(0x100) & 1) {
            p->texture = D_00276820[0][0];
        } else {
            p->texture = D_00276820[0][1];
        }
        p->angle = func_001633D0();
        vars = &p->vars;
        p->life = 4;
        p->size = size * 210000.0f;
        angle = func_00472690();
        speed = func_004725D8(0.0015f, 0.0025f);
        set_polar(&vars->velocity, angle, speed);
        vars->rise = rise;
    }
    return p;
}
