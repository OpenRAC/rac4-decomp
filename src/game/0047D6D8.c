/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    f32 radius;
} Moby;

typedef struct {
    vu0_q end[2];
} Capsule;

extern s32 func_0046C590(void *, void *);

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(a, b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* The surface of an object: of its collision capsules, or of one ball if it has none or too many. */
f32 func_0047D6D8(Moby *moby) {
    Capsule *capsules = (Capsule *)0x70000000;
    f32 area;
    s32 i, count;

    if (!moby) {
        return 0.0f;
    }
    count = func_0046C590(moby, capsules);
    if (count < 1 || count > 64) {
        f32 r = moby->radius * 0.0009765625f;

        return r * 12.566371f * r;
    }
    area = 0.0f;
    for (i = 0; i < count; i++) {
        vu0_q a = capsules[i].end[0];
        vu0_q b = capsules[i].end[1];
        f32 rb = vec_w(b);
        f32 ra = vec_w(a);

        if (rb == 0.0f) {
            area += ra * 12.566371f * ra;
        } else {
            f32 mean = (ra + rb) * 0.5f;

            area += ra * 6.2831855f * ra;
            area += rb * 6.2831855f * rb;
            area += distance(a, b) * 3.14159274f * 2.0f * mean;
        }
    }
    return area;
}
