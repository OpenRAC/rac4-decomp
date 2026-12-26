/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern const f32 voice_noise_band_period_limits[];
extern const f32 voice_noise_band_levels[];
extern f32 voice_fast_log2(f32 value);

/* Returns the noise level for a period band plus half the log of scale. */
f32 voice_noise_gain(f32 period, f32 spacing)
{
    s32 band;
    for (band = 0; band < 5; ++band) {
        if (voice_noise_band_period_limits[band] < period) {
            break;
        }
    }
    return (voice_noise_band_levels[band] + voice_fast_log2(spacing) * 0.5f) +
           -5.045318603515625f;
}
