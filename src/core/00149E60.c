/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "vu0.h"

extern const f32 D_001A194C;

/* func_00149E60: Rank count pairs in table by squared distance to point. Write the k
 * closest indices to nearest in order, up to four. */
void func_00149E60(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k)
{
    f32 distances[4];
    s32 pairIndex;
    s32 rank;
    f32 distance;

    for (pairIndex = 0; pairIndex < k; pairIndex++) {
        nearest[pairIndex] = 0;
        distances[pairIndex] = D_001A194C;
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
