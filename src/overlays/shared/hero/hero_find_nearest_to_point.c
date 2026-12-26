/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *hero_pointers_l01[];

/* Returns the hero nearest to point out of the ten hero slots, or 0. */
u8 *hero_find_nearest_to_point(vu0_q point) {
    vu0_q ones;
    union { vu0_q q; f32 x; } norm;
    int remaining;
    u8 *item, *nearest;
    u8 **cursor;
    vu0_q a, b, v;
    f32 distance;
    f32 nearest_distance = 999999.0f;

    cursor = hero_pointers_l01;
    item = *cursor;
    nearest = 0;
    ones = vu0_ones();
    remaining = 9;
    do {
        if (item) {
            a = *(vu0_q *)(item + 0xA0);
            b = point;
            v = vu0_sub_xyz(b, a);
            norm.q = vu0_reduce_xyz(vu0_square(v), ones);
            distance = vu0_read_x(norm.q);
            if (distance < nearest_distance) {
                nearest_distance = distance;
                nearest = item;
            }
        }
        item = *++cursor;
    } while (--remaining >= 0);
    return nearest;
}
