/* cflags: @divpad */
#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x1650];
    f32 base;
    f32 lower;
    f32 upper;
} MenuProfile;

extern MenuProfile online_session_state_pal;
extern f32 float_clamp_mp_menu(f32, f32, f32);

/* Normalize the signed difference and select the bounds for the clamp. */
f32 mp_skill_scale_difference(s32 a, s32 b, f32 x, f32 y)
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
        profile = &online_session_state_pal;
        x *= y;
        x += profile->base;
        x /= profile->base;
        lo = profile->lower;
        hi = profile->upper;
    } else {
        x = y - x;
        x /= online_session_state_pal.base, lo = -1.0f, hi = 1.0f;
    }
    return float_clamp_mp_menu(x, lo, hi);
}
