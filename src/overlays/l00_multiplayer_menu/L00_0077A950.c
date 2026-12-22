/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad00[0x1650];
    f32 base;
    f32 lower;
    f32 upper;
} MenuProfile;

extern MenuProfile D_00172160;
extern f32 func_L00_0077A8C0(f32, f32, f32);

/* Normalize the signed difference and select the bounds for the clamp. */
f32 func_L00_0077A950(s32 a, s32 b, f32 x, f32 y)
{
    f32 lo, hi;
    s32 difference = (s32)((u32)a - (u32)b);

    if (difference) {
        MenuProfile *profile;

        x = y - x;
        y = 1.0f;
        if (difference < 0) {
            y = -1.0f;
        }
        profile = &D_00172160;
        x *= y;
        x += profile->base;
        x /= profile->base;
        lo = profile->lower;
        hi = profile->upper;
    } else {
        x = y - x;
        x /= D_00172160.base, lo = -1.0f, hi = 1.0f;
    }
    return func_L00_0077A8C0(x, lo, hi);
}
