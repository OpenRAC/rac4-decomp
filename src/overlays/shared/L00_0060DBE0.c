/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    s32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
} Entry;

typedef struct {
    s32 f0;
    s32 color;
    u8 f8;
    u8 f9;
    union {
        s16 both;
        u8 part[2];
    } life;
    s32 tail_color;
    vu0_q pos;
    vu0_q tail_pos;
    vu0_q vel;
} P;

extern Entry D_004C9CE0[];
extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

/* v with its x (y) lane times k. */
static __inline__ vu0_q times_x(vu0_q v, vu0_q k) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

static __inline__ vu0_q times_y(vu0_q v, vu0_q k) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* Moves a falling particle on, slows it, and fades its two colors near the end of its life. */
void func_L00_0060DBE0(P *p) {
    s32 fade = (u16)p->life.both >> 8;
    u32 life;

    p->life.both &= 0xFF;
    if (func_00453508(&p->life.both) != 0) {
        func_00490AC8(p);
        return;
    }
    p->pos = vu0_add_xyz(p->pos, p->vel);
    life = p->life.part[0];
    p->life.both |= fade << 8;
    {
        f32 k = D_004C9CE0[p->f8].f8;
        f32 g = D_004C9CE0[p->f8].f4;
        p->vel = times_x(p->vel, vu0_float_here(k));
        p->vel = times_y(p->vel, vu0_float_here(k));
        p->vel = vu0_sub_z(p->vel, vu0_float_here(vec_w(p->vel)));
        p->tail_pos = vu0_sub_xyz(p->pos, vu0_scale_xyz(p->vel, vu0_float_here(g)));
        p->tail_pos = vu0_set_w(p->tail_pos, vu0_unit_r());
    }
    if (life < fade) {
        f32 r = (f32)(s32)life / (f32)fade;
        s32 alpha = (s32)(r * 128.0f) << 24;
        s32 c1 = p->color & 0xFFFFFF;
        s32 c2;

        p->color = alpha | c1;
        alpha = (s32)(r * 96.0f) << 24;
        c2 = p->tail_color & 0xFFFFFF;
        p->tail_color = alpha | c2;
    }
}
