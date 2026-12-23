/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    vu0_q velocity;
} Particle;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

/* Fades and shrinks with the life left over the total in the velocity's w, and moves by the velocity. */
void func_L00_00614718(Particle *p) {
    vu0_q velocity = p->velocity;
    f32 f = (f32)p->life / vec_w(velocity);

    velocity = vu0_set_w(velocity, vu0_w_bits(0));
    p->color = ((s32)(f * 38.0f) << 24) | 0x808080;
    p->angle = (s32)(f * 33.0f);
    p->position = vu0_add_xyz(p->position, velocity);
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    }
}
