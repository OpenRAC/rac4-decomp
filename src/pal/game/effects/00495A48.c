/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 rate;
    f32 end_size;
    u8 pad18[4];
    u8 phase;
    u8 alpha;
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

extern u8 *D_00270A74[];
extern u8 *D_00270B9C[];
extern u8 *D_00270BB0[];
extern Particle *func_00491450(s32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);

/* Spawns a slowly spinning puff: a random one of three textures and spin, a life of 100 to 120 scaled by 5/6, and the velocity
 * with a random fall rate in its w. */
Particle *func_00495A48(vu0_q *position, vu0_q *velocity, s32 unused, u8 alpha, f32 size, f32 end_size) {
    Particle *p = func_00491450(0x7E);

    if (p != 0) {
        Vars *vars;
        s32 pick;
        f32 fall;

        p->blend = 0;
        p->kind = 0x42;
        p->render = 0x44;
        vars = &p->vars;
        pick = func_00472E70(0, 2);
        if (pick == 0) {
            p->texture = *D_00270BB0[0];
        } else if (pick == 1) {
            p->texture = *D_00270A74[0];
        } else if (pick == 2) {
            p->texture = D_00270B9C[0][10];
        }
        p->size = size * 210000.0f;
        p->angle = func_00472E40(255);
        p->life = (func_00472E70(100, 120) * 5 + 2) / 6;
        vars->phase = 0;
        vars->rate = 1.0f / p->life;
        vars->end_size = end_size;
        vars->alpha = alpha;
        p->position = *position;
        vars->velocity = *velocity;
        fall = func_00472EB8(1.6f, 6.0f) * 0.00040000002f;
        vars->velocity = vu0_set_w(vars->velocity, vu0_upper((u64)vu0_bits(fall) << 32));
    }
    return p;
}
