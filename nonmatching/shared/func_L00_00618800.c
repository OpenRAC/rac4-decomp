/* Not matching yet: SIZE ours 456 / disc 464 (tools/try_func.py func_L00_00618800 --diff). Not part of the build. */
/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 maxAlpha;
    s32 timed;
} Drift;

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
    Drift drift;
} Particle;

extern f32 D_0022C9C0[];
extern vu0_q D_00222590[];
extern vu0_q D_0022C9E0[];
extern s32 D_002225A4;
extern s32 D_0021DDB8;
extern s32 func_00453508(s16 *);
extern f32 func_00453940(f32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern void func_00490AC8(Particle *);

static __inline__ void vecAdd(vu0_q *out, vu0_q *a, vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ s32 shouldFade(Particle *p, Drift *d, f32 *cam) {
    s32 end = 0;
    if (((f32 *)&p->position)[2] - cam[2] < -7.0f || (d->timed != 0 && func_00453508(&p->life))) {
        end = 1;
    }
    return (u8)end;
}
/* Update of a drifting particle: it fades in, fades out once it is seven below the camera or its timer ends,
 * then frees itself and lowers the shared count. Without a timer it also sways. */
void func_L00_00618800(Particle *p) {
    Drift *d = &p->drift;
    s32 alpha;
    s32 color;
    f32 height;

    if (shouldFade(p, d, D_0022C9C0)) {
        alpha = d->maxAlpha - 1;
        d->maxAlpha = alpha;
        if (alpha <= 0) {
            func_00490AC8(p);
            D_002225A4--;
            return;
        }
        p->color = (p->color & 0xFFFFFF) + (alpha << 24);
    } else {
        color = p->color;
        if ((color >> 24) < d->maxAlpha) {
            p->color = color + 0x1000000;
        }
    }
    if (((s32)p & 0x80) == 0) {
        p->angle += 2;
    } else {
        p->angle -= 2;
    }
    vecAdd(&p->position, &p->position, &d->velocity);
    vecAdd(&p->position, &p->position, D_00222590);
    func_004EDD90(&p->position, &p->position, 0);
    if (d->timed == 0) {
        height = func_00453940((f32)(D_0021DDB8 & (p->life - 1)) / (f32)p->life * 6.2831855f);
        p->position = vu0_add_xyz(vu0_scale_xyz(D_0022C9E0[1], vu0_float_x(height * 0.016666668f)), p->position);
    }
}
