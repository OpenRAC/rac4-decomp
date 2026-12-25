/* cflags: -ffast-math */
#include "common.h"

/* Returns the moby's eased progress value at pvars+0x3C, clamped to 0..1. */
f32 func_L01_004D94B0(const u8 *moby)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    f32 progress = *(const f32 *)(vars + 0x3C);
    progress = progress > 1.0f ? 1.0f : progress;
    progress = progress < 0.0f ? 0.0f : progress;
    return progress;
}
