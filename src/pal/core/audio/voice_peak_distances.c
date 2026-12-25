#include "common.h"
#include "names/pal/core.h"

/* Builds a list of at most capacity weight and distance pairs from the peaks: the peaks themselves,
   then pairs one and two apart (product of levels, difference of positions); from 10 entries up
   drops those with weight 0.05 or less. */
void voice_peak_distances(f32 *levels, f32 *places, s32 peak_count, f32 *weights, f32 *distances, s32 *count_out, s32 capacity, f32 unused) {
    s32 count = 0;
    s32 n;
    s32 i;
    s32 kept;

    n = (capacity < peak_count) ? capacity : peak_count;
    for (i = 0; i < n; i++) {
        weights[count] = levels[i];
        distances[count] = places[i];
        count++;
    }
    n = (capacity - count < peak_count - 1) ? capacity - count : peak_count - 1;
    for (i = 0; i < n; i++) {
        weights[count] = levels[i + 1] * levels[i];
        distances[count] = places[i + 1] - places[i];
        count++;
    }
    n = (capacity - count < peak_count - 2) ? capacity - count : peak_count - 2;
    for (i = 0; i < n; i++) {
        weights[count] = levels[i + 2] * levels[i];
        distances[count] = places[i + 2] - places[i];
        count++;
    }
    *count_out = count;
    if (count >= 10) {
        kept = 0;
        for (i = 0; i < count; i++) {
            if (0.05f < weights[i]) {
                weights[kept] = weights[i];
                distances[kept] = distances[i];
                kept++;
            }
        }
        *count_out = kept;
    }
}
