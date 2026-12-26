/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/resident_data.h"

extern const f32 voice_nearest_pairs_start_distance;

/* `voice_find_nearest_pairs`: Rank count pairs in table by squared distance to point. Write the k
 * closest indices to nearest in order, up to four. */
void voice_find_nearest_pairs(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k)
{
    f32 distances[4];
    s32 pairIndex;
    s32 rank;
    f32 distance;

    for (pairIndex = 0; pairIndex < k; pairIndex++) {
        nearest[pairIndex] = 0;
        distances[pairIndex] = voice_nearest_pairs_start_distance;
    }
    for (pairIndex = 0; pairIndex < count; pairIndex++) {
        distance = dist2_asm(point, table);
        table += 2;
        if (distance < distances[k - 1]) {
            rank = k - 1;
            while (rank > 0 && distance <= distances[rank - 1]) {
                distances[rank] = distances[rank - 1];
                nearest[rank] = nearest[rank - 1];
                rank--;
            }
            distances[rank] = distance;
            nearest[rank] = pairIndex;
        }
    }
}
