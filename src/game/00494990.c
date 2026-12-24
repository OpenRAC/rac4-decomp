/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 height;
    s16 half_life;
    s16 variant;
    f32 end_size;
    f32 turn;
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

extern u8 *D_00270AB0[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);

/* Spawns a puff of random size that moves at velocity, doubles in size and turns from a random angle. */
Particle *func_00494990(vu0_q *position, vu0_q *velocity, s32 life) {
    Particle *p = func_00490968(0x66);

    if (p != 0) {
        Vars *vars = &p->vars;
        f32 fall;

        p->kind = 0x42;
        p->render = 0x44;
        p->blend = 0;
        p->texture = *D_00270AB0[0];
        p->size = func_004725D8(0.03f, 0.175f) * 210000.0f;
        p->angle = func_00472560(255);
        p->life = life;
        p->position = *position;
        p->vars.velocity = *velocity;
        fall = func_004725D8(4.6f, 8.6f) * 0.00027777777f;
        p->vars.velocity = vu0_set_w(p->vars.velocity, vu0_upper((u64)vu0_bits(fall) << 32));
        vars->end_size = p->size * 2.0f;
        vars->variant = func_00472590(0, 3);
        vars->half_life = life / 2;
        vars->turn = func_00472690();
        vars->height = func_00473FE8(p->position, 0, 0, 0.5f, 32.0f);
    }
    return p;
}
