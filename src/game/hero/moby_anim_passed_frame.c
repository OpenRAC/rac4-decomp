#include "common.h"
#include "names/game.h"

extern f32 moby_compute_anim_time(u8 *);

/* Quantize the position and the endpoints. The interpolated endpoint is inclusive. */
s32 moby_anim_passed_frame(u8 *moby, f32 value) {
    f32 cur = moby_compute_anim_time(moby);
    f32 len = *(f32 *)(moby + 0x48);
    s32 v = (s32)(value * 4096.0f + 0.5f);
    s32 lo = (s32)(cur * 4096.0f + 0.5f);
    s32 hi = (s32)((cur - len * 0.5f) * 4096.0f + 0.5f);

    if (len < 0.0f) {
        if (v >= lo && v < hi) {
            return 1;
        }
        return 0;
    }
    if (v <= lo && v > hi) {
        return 1;
    }
    return 0;
}
