/* Not matching yet: SIZE ours 368 / disc 372 (tools/try_func.py func_L00_006195F0 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    u32 endColor;
    vu0_q head;
    vu0_q end;
    vu0_q velocity;
} Ray;

extern u8 *D_002768D4;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Ray *);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);

/* Moves a ray particle by its velocity with its other end a fixed length behind, fading both ends in the last
 * frames; frees it when the timer ends. */
void func_L00_006195F0(Ray *p) {
    vu0_q old, head, trail, velocity;
    s32 alpha;
    f32 len;

    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    } else {
        p->texture = *D_002768D4;
        old = p->head;
        velocity = p->velocity;
        trail = vu0_add_xyz(old, velocity);
        p->head = trail;
        trail = vu0_sub_xyz(trail, old);
        trail = vu0_resize(trail, vec_w(velocity) * 1.35f);
        p->end = vu0_sub_xyz(p->head, trail);
        func_004EDD90(&p->head, &p->head, 0);
        func_004EDD90(&p->end, &p->end, 0);
        if (p->life < p->spin) {
            alpha = (f32)p->life / (f32)p->spin * 127.0f;
            p->color = (alpha << 24) | (p->color & 0xFFFFFF);
            p->endColor = (alpha << 24) | (p->endColor & 0xFFFFFF);
        }
    }
}
