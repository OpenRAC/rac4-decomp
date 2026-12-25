/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern f32 *voice_cosine_table;

/* Steps x by step up to end; for each x sums base + w[i] * `voice_cosine_table`[(t * k[i] + 0x800000) >> 24] over n entries, t = (s32)(x * 4096 + 0.5), and stores a sum above *best into *best and its x into *bestX. */
void voice_search_cosine_peak(f32 *best, s32 n, f32 *w, s32 *k, f32 *bestX, f32 step, f32 x, f32 end, f32 base)
{
    f32 scale = 4096.0f;

    for (; x <= end; x += step) {
        f32 sum = base;
        s32 t = (s32)(x * scale + 0.5f);
        s32 i;

        for (i = 0; i < n; i++) {
            sum += w[i] * voice_cosine_table[(u32)(t * k[i] + 0x800000) >> 24];
        }
        if (*best < sum) {
            *best = sum;
            *bestX = x;
        }
    }
}
