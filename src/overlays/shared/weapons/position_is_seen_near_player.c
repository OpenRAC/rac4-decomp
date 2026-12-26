/* cflags: -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

typedef struct {
    u8 pad00[0x31];
    u8 enabled;
} ProximityObject;

extern Player *local_hero_get(s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 *hero_count_ptr;

/* Test the point with w = 0.5, then look for a player within six units.
 * Only the squared xyz distance in the x lane enters the comparison. */
s32 position_is_seen_near_player(const ProximityObject *obj, const vu0_q *point)
{
    vu0_q distanceSq[1];
    vu0_q delta;
    s32 i;
    f32 threshold;
    s32 result;
    s32 *playerCount;

    if (!obj->enabled)
        return 0;

    threshold = 36.0f;
    result = camera_test_sphere(vu0_set_w(*point, vu0_w_const(0x3F00)), threshold, NULL);
    if (!result)
        return 0;

    playerCount = hero_count_ptr;
    i = 0;
    if (*playerCount > 0) {
        do {
            delta = vu0_sub_xyz(local_hero_get(i)->position, *point);
            distanceSq[0] = vu0_reduce_xyz(vu0_mul(delta, delta), vu0_ones());
            if (vec_x(distanceSq[0]) < threshold)
                return 1;
            i++;
        } while (i < *hero_count_ptr);
    }
    return 0;
}
