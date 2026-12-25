/* Not matching yet: BYTES 14/224 (5 words differ) (tools/try_func.py func_L00_0058CAF0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 pad0[20];
    vu0_q position;
} Camera;

typedef struct {
    s32 pad0[28];
    u8 *data;
} Object;

static __inline__ vu0_q reach_of(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, sum, scale;
    vu0_q saved[2];
    s32 bits, state, word;

    r = v;
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));    sum = vu0_sum_scheduled_xyz(vu0_square(r), weight); __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Pulls a position to a length from its anchor, then returns the offset of a point at a length from the object. */
void func_L00_0058CAF0(Object *object, vu0_q *out, vu0_q *position, const vu0_q *anchor, const vu0_q *origin, f32 pull, f32 reach) {
    Camera *part = (Camera *)(object->data + 0x60);
    vu0_q step = reach_of(vu0_sub_xyz(*position, *anchor), pull);

    *position = vu0_add_xyz(*position, step);
    step = vu0_sub_xyz(*position, part->position);
    step = vu0_resize_at(&step, reach);
    *out = vu0_sub_xyz(vu0_add_xyz(part->position, step), *origin);
}
