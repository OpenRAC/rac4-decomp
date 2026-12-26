/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0xC];
    f32 radius;
} Moby;

typedef struct {
    vu0_q end[2];
} Capsule;

extern s32 moby_collect_volumes(void *, void *);

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q weight, d;

    d = vu0_sub_xyz(a, b);
    weight = vu0_ones();
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* The surface of an object: of its collision capsules, or of one ball if it has none or too many. */
f32 moby_get_surface_area(Moby *moby) {
    Capsule *capsules = (Capsule *)0x70000000;
    f32 area;
    s32 i, count;

    if (!moby) {
        return 0.0f;
    }
    count = moby_collect_volumes(moby, capsules);
    if (count < 1 || count > 64) {
        f32 r = moby->radius * 0.0009765625f;

        return r * 12.566371f * r;
    }
    area = 0.0f;
    for (i = 0; i < count; i++) {
        vu0_q a = capsules[i].end[0];
        vu0_q b = capsules[i].end[1];
        f32 radius_b = vec_w(b);
        f32 radius_a = vec_w(a);

        if (radius_b == 0.0f) {
            area += radius_a * 12.566371f * radius_a;
        } else {
            f32 mean_radius = (radius_a + radius_b) * 0.5f;

            area += radius_a * 6.2831855f * radius_a;
            area += radius_b * 6.2831855f * radius_b;
            area += distance(a, b) * 3.14159274f * 2.0f * mean_radius;
        }
    }
    return area;
}
