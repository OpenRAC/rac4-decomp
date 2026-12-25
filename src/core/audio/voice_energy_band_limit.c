#include "common.h"
#include "names/core.h"

/* Returns the count of leading bins that hold 95 percent of the energy of energy, at least 76. */
s32 voice_energy_band_limit(f32 *energy, s32 count)
{
    f32 *p;
    f32 total;
    f32 tail;
    f32 tail_limit;
    s32 n;
    s32 i;

    n = count - 1;
    total = 0.0f;
    i = n;
    if (i >= 0) {
        p = (f32 *)((u32)(i * 4) + (u32)energy);
        do {
            total += *p;
            i--;
            p--;
        } while (i >= 0);
    }
    tail_limit = total * 0.05f;

    tail = 0.0f;
    i = n;
    if (i >= 0) {
        p = (f32 *)((u32)(i * 4) + (u32)energy);
        tail = *p + tail;
        if (!(tail_limit <= tail)) {
            i--;
            p--;
            while (i >= 0) {
                tail += *p;
                if (tail_limit <= tail)
                    break;
                i--;
                p--;
            }
        }
    }
    i += 2;
    return i > 0x4B ? i : 0x4C;
}
