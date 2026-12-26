
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern const f32 voice_nearest_pair_start_distance[];

/* Returns the index of the pair in pairs nearest to the pair at target, over count pairs. */
s32 voice_nearest_pair(f32 *target, f32 *pairs, s32 count) {
    s32 i = 0;
    f32 best_distance = voice_nearest_pair_start_distance[0];
    s32 best_index = 0;

    if (count > 0) {
        f32 refx = target[0];
        f32 refy = target[1];
        for (; i < count; i++) {
            f32 delta = *pairs++ - refx;
            f32 distance = delta * delta;
            delta = *pairs++ - refy;
            distance = distance + delta * delta;
            if (distance < best_distance) {
                best_distance = distance;
                best_index = i;
            }
        }
    }
    return best_index;
}
