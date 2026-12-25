/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern const f32 D_001A39A0[];
extern const f32 D_001A3988[];
extern f32 func_00147DE0(f32 value);

/* Returns the noise level for a period band plus half the log of scale. */
f32 voice_noise_gain(f32 period, f32 spacing)
{
    s32 band;
    for (band = 0; band < 5; ++band) {
        if (D_001A39A0[band] < period) {
            break;
        }
    }
    return (D_001A3988[band] + func_00147DE0(spacing) * 0.5f) +
           -5.045318603515625f;
}
