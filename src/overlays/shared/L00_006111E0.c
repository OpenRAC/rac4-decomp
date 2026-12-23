/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 rate;
    s32 to;
    s32 from;
    u8 spin;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

/* Spins, moves by the velocity, fades its colour in and out over the life and frees itself at the end. */
void func_L00_006111E0(Particle *p) {
    Motion *motion = &p->motion;

    p->angle += motion->spin;
    p->position = vu0_add_xyz(p->position, p->motion.velocity);
    p->color = func_00453C68(motion->from, motion->to, fabs_asm((f32)p->life * motion->rate - 1.0f));
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    }
}
