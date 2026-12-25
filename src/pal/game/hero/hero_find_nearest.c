/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 *hero_list[];

/* Returns the squared distance from point to the nearest of the ten heroes (9999 if none is
   closer), storing that hero in out when given. */
f32 hero_find_nearest(const vu0_q *point, u8 **out) {
    vu0_q ones;
    union { vu0_q q; f32 x; } norm;
    int left;
    u8 *hero;
    u8 **cursor;
    vu0_q a, b, v;
    f32 distance;
    f32 nearest = 9999.0f;

    cursor = hero_list;
    hero = *cursor;
    ones = vu0_ones();
    left = 9;
    do {
        if (hero) {
            a = *(vu0_q *)(hero + 0xA0);
            b = *point;
            v = vu0_sub_xyz(a, b);
            norm.q = vu0_reduce_xyz(vu0_square(v), ones);
            distance = vu0_read_x(norm.q);
            if (distance < nearest) {
                nearest = distance;
                if (out) {
                    *out = hero;
                }
            }
        }
        hero = *++cursor;
    } while (--left >= 0);
    return nearest;
}
