/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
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

extern u8 *D_00270AFC[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

/* Spawns a puff of random size that moves at velocity, doubles in size and turns from a random angle. */
Particle *func_00494CA8(vu0_q *position, vu0_q *velocity, s32 life) {
    Particle *p = func_00490968(0x79);

    if (p != 0) {
        Vars *vars = &p->vars;
        f32 fall;

        p->kind = 0x42;
        p->render = 0x44;
        p->blend = 0;
        p->texture = *D_00270AFC[0];
        p->size = func_004725D8(0.05f, 0.15f) * 210000.0f;
        p->angle = func_00472560(255);
        p->life = life;
        p->color = 0x7F204040;
        p->position = *position;
        p->vars.velocity = *velocity;
        fall = func_004725D8(0.6f, 2.6f) * 0.00027777777f;
        p->vars.velocity = vu0_set_w(p->vars.velocity, vu0_upper((u64)vu0_bits(fall) << 32));
        vars->end_size = p->size * 2.0f;
        vars->variant = func_00472590(0, 3);
        vars->half_life = life / 2;
        vars->turn = func_00472690();
    }
    return p;
}
