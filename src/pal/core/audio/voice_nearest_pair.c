
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const f32 voice_nearest_pair_start_distance[];

/* Returns the first index whose squared distance improves the external threshold. */
s32 voice_nearest_pair(f32 *arg0, f32 *arg1, s32 arg2) {
    s32 i = 0;
    f32 best = voice_nearest_pair_start_distance[0];
    s32 result = 0;

    if (arg2 > 0) {
        f32 refx = arg0[0];
        f32 refy = arg0[1];
        for (; i < arg2; i++) {
            f32 delta = *arg1++ - refx;
            f32 distance = delta * delta;
            delta = *arg1++ - refy;
            distance = distance + delta * delta;
            if (distance < best) {
                best = distance;
                result = i;
            }
        }
    }
    return result;
}
