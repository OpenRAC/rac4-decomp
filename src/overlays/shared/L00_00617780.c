/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    u32 endColor;
    vu0_q head;
    vu0_q end;
    vu0_q velocity;
} Spark;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Spark *);

/* Moves a spark under drag and gravity, stretches its tail behind it and fades both ends out. */
void func_L00_00617780(Spark *p) {
    vu0_q head;
    vu0_q vel;
    vu0_q a, b, c;
    vu0_q tail;
    f32 drag;
    f32 len;

    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    } else {
        vel = p->velocity;
        head = vu0_add_xyz(p->head, vel);
        p->head = head;
        drag = vu0_lane_w(p->end);
        len = 2.0f;
        if (drag != 0.99f) {
            len = 3.0f;
        }
        a = vu0_scale_x(vel, vu0_float_here(drag));
        p->velocity = a;
        b = vu0_scale_y(a, vu0_float_here(drag));
        p->velocity = b;
        c = vu0_sub_z(b, vu0_float_here(vec_w(b)));
        p->velocity = c;
        tail = vu0_sub_xyz(head, vu0_scale_xyz(c, vu0_float_here(len)));
        p->end = tail;
        p->end = vu0_set_w(tail, vu0_w_float(drag));
        if (p->life < p->spin) {
            f32 t = (f32)p->life / (f32)p->spin;
            u32 end = p->endColor;
            u32 rgb = p->color;
            u32 alpha;

            alpha = (s32)(t * 128.0f) << 24;
            p->color = alpha | (rgb & 0xFFFFFF);
            alpha = (s32)(t * 96.0f) << 24;
            p->endColor = alpha | (end & 0xFFFFFF);
        }
    }
}
