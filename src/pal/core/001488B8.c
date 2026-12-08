/* cflags: -G0 */
#include "common.h"

extern f32 *D_0016F89C;

/* Steps x by step up to end; for each x sums base + w[i] * D_0016F89C[(t * k[i] + 0x800000) >> 24] over n entries, t = (s32)(x * 4096 + 0.5), and stores a sum above *best into *best and its x into *bestX. */
void func_001488B8(f32 *best, s32 n, f32 *w, s32 *k, f32 *bestX, f32 step, f32 x, f32 end, f32 base)
{
    f32 scale = 4096.0f;

    for (; x <= end; x += step) {
        f32 sum = base;
        s32 t = (s32)(x * scale + 0.5f);
        s32 i;

        for (i = 0; i < n; i++) {
            sum += w[i] * D_0016F89C[(u32)(t * k[i] + 0x800000) >> 24];
        }
        if (*best < sum) {
            *best = sum;
            *bestX = x;
        }
    }
}
