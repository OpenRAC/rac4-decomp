/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[4];
    s32 offset;
    u8 pad08[4];
    s32 size;
} Track;

typedef struct {
    u8 pad00[0x10];
    Track *track;
} Model;

typedef struct {
    u8 pad00[0x24];
    Model *model;
    u8 pad28[0x48];
    f32 scale;
} Obj;

static __inline__ vu0_q set_xyz(vu0_q v, vu0_q a) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The points of an object's packed table, scaled to world size; returns how many were written. */
s32 func_0043FB38(Obj *o, vu0_q *out, s32 max) {
    Track *t = o->model->track;
    s32 n;
    s32 i;
    s16 *p;
    f32 scale;

    if (t == 0) return 0;
    p = (s16 *)((u8 *)t + t->offset + 0x10);
    n = t->size / 8;
    scale = o->scale * 0.0009765625f;
    if (max < n) n = max;
    for (i = 0; i < n; i++) {
        f32 x = p[0];
        f32 y = p[1];
        f32 z = p[2];
        vu0_q v = out[i];

        out[i] = set_xyz(v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        out[i] = vu0_scale_xyz(out[i], vu0_float_x(scale));
        out[i] = with_w_one(out[i]);
        p += 4;
    }
    return n;
}
