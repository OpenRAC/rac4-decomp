/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"

extern u8 *hero_list_l05[];

/* Returns the horizontal distance from the point to the nearest of the ten heroes and, when out
   is given, stores that hero there. */
f32 hero_nearest_distance_xy(const vu0_q *point, u8 **out) {
    union { vu0_q q; f32 x; } squared;
    union { vu0_q q; f32 x; } norm;
    int remaining;
    u8 *hero;
    u8 **slot;
    vu0_q hero_position, target, difference;
    f32 distance;
    f32 best = 1e+10f;

    slot = hero_list_l05;
    hero = *slot;
    remaining = 9;
    do {
        if (hero) {
            hero_position = *(vu0_q *)(hero + 0xA0);
            target = *point;
            difference = vu0_sub_xyz(hero_position, target);
            norm.q = vu0_sqrt_x(&squared.q, vu0_sum_xy(vu0_square(difference)));
            distance = vu0_read_x(norm.q);
            if (distance < best) {
                best = distance;
                if (out) {
                    *out = hero;
                }
            }
        }
        hero = *++slot;
    } while (--remaining >= 0);
    return best;
}
