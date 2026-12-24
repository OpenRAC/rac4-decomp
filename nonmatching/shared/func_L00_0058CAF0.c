/* Not matching yet: SIZE ours 232 / disc 224 (tools/try_func.py func_L00_0058CAF0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q resizeT(const vu0_q *v, f32 length) {
    vu0_q out, r, sum, weight;
    vu0_q saved[2];
    s32 bits, q;

    weight = vu0_ones();
    vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_square(out), weight), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

typedef struct {
    s32 pad0[20];
    vu0_q position;
} Camera;

typedef struct {
    s32 pad0[28];
    u8 *data;
} Object;

/* Pulls a position to a length from its anchor, then returns the offset of a point at a length from the object. */
void func_L00_0058CAF0(Object *object, vu0_q *out, vu0_q *position, const vu0_q *anchor, const vu0_q *origin, f32 pull, f32 reach) {
    Camera *part = (Camera *)(object->data + 0x60);

    vu0_q step;

    {
        vu0_q from = vu0_sub_xyz(*position, *anchor);
        step = resizeT(&from, pull);
    }
    *position = vu0_add_xyz(*position, step);
    step = vu0_sub_xyz(*position, part->position);
    step = resizeT(&step, reach);
    *out = vu0_sub_xyz(vu0_add_xyz(part->position, step), *origin);
}
