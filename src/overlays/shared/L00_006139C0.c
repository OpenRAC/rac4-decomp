/* cflags: -mvu0-use-vf0-vf2 */
#include "pal/effect_bounds.h"

extern f32 func_00472630(f32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

typedef struct {
    u8 pad00[0x150];
    vu0_q point1, point3;
    u8 pad170[0x270 - 0x170];
    vu0_q point2;
} AttachmentPoints;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    AttachmentPoints *points;
} AttachmentOwner;

typedef struct {
    vu0_q delta;
    f32 scale;
    s16 factor;
    s16 mode;
    u32 color;
    AttachmentOwner *owner;
} Motion;

typedef struct {
    u8 pad00[4];
    u32 color;
    u8 phase;
    u8 pad09;
    s16 life;
    u8 pad0C[4];
    vu0_q position;
    Motion motion;
} Effect;

void func_L00_006139C0(Effect *fx) {
    Motion *m;
    vu0_q delta;
    s32 n;
    s16 mode, time, factor;
    f32 scale;
    u32 color;

    m = &fx->motion;
    if ((u8)effect_outside_bounds(fx->position))
        goto remove;

    mode = m->mode;
    if (mode == 1) {
        fx->position = m->owner->points->point1;
    } else if (mode == 3) {
        fx->position = m->owner->points->point3;
    } else if (mode == 2) {
        fx->position = m->owner->points->point2;
    } else if (mode == 4) {
        /* Follow the owner with a vertical offset of 0.2. */
        fx->position = m->owner->position;
        fx->position = vu0_add_z(fx->position, vu0_scalar(0x3E4CCCCD));
    } else {
        delta = m->delta;
        fx->position = vu0_add_xyz(fx->position, delta);
    }
    if ((u8)effect_outside_bounds(fx->position))
        goto remove;

    n = fx->phase;
    n += (s32)func_00472630(0.0f, 64.0f);
    if (n >= 256)
        n -= 255;
    fx->phase = n;
    if (func_00453508(&fx->life)) {
    remove:
        func_00490AC8(fx);
        return;
    }
    time = fx->life;
    scale = m->scale;
    factor = m->factor;
    color = m->color;
    fx->color = ((u32)(s32)((f32)time * scale * (f32)factor) << 24) | color;
}
