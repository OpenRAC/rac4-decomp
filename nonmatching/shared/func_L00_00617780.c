/* Not matching yet: BYTES 35/388 (tools/try_func.py func_L00_00617780 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

/* A float's word as the x lane of a quadword. */
#define float_x(value)                                              \
    __extension__({                                                 \
        vu0_q x_;                                                   \
        __asm__("move %0, %1" : "=r"(x_) : "r"((f32)(value)));      \
        x_;                                                         \
    })

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    u32 endColor;
    vu0_q head;
    f32 end[3];
    f32 drag;
    vu0_q velocity;
} Spark;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Spark *);
static __inline__ vu0_q mul_x(vu0_q v, vu0_q s) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

static __inline__ vu0_q mul_y(vu0_q v, vu0_q s) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* The w lane of a vector in memory. */
static __inline__ f32 load_lane_w(const vu0_q *p) {
    f32 r;
    s32 a;
    __asm__("lwc1 %0, 12+%2" : "=f"(r), "=r"(a) : "m"(*p));
    return r;
}

/* Moves a spark under drag and gravity, stretches its tail behind it and fades it out. */
void func_L00_00617780(Spark *p) {
    vu0_q head;
    vu0_q vel;
    vu0_q a, b, c;
    vu0_q tail;
    f32 drag;
    f32 len;
    f32 limit;
    f32 factor;

    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    } else {
        vel = p->velocity;
        head = vu0_add_xyz(p->head, vel);
        p->head = head;
        drag = load_lane_w((vu0_q *)p->end);
        factor = drag;
        len = 2.0f;
        if (drag != 0.99f) {
            len = 3.0f;
        }
        a = mul_x(vel, float_x(factor));
        p->velocity = a;
        b = mul_y(a, float_x(factor));
        p->velocity = b;
        c = vu0_sub_z(b, float_x(vec_w(b)));
        p->velocity = c;
        tail = vu0_sub_xyz(head, vu0_scale_xyz(c, float_x(len)));
        *(vu0_q *)p->end = tail;
        *(vu0_q *)p->end = vu0_set_w(tail, vu0_w_float(factor));
        if (p->life < p->spin) {
            f32 t = (f32)p->life / (f32)p->spin;
            u32 end = p->endColor;
            u32 rgb = p->color;

            end = ((s32)(t * 96.0f) << 24) | (end & 0xFFFFFF);
            p->endColor = end;
            rgb = ((s32)(t * 128.0f) << 24) | (rgb & 0xFFFFFF);
            p->color = rgb;
        }
    }
}
