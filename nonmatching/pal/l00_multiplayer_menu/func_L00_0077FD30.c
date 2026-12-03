/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE ours 136 / disc 140. The sign branch and division use different
 * scheduling, and the two profile bound loads appear in the opposite order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0077FD30 nonmatching/pal/l00_multiplayer_menu/func_L00_0077FD30.c --diff
 */
#include "common.h"
#include "pal/profile_001721E0.h"

typedef struct {
    Type4 prefix;
    u8 pad[0x1650 - sizeof(Type4)];
    f32 scale;
    f32 lower;
    f32 upper;
} ProfileSpanView;

extern f32 func_L00_0077A8C0(f32 value, f32 low, f32 high);

/* Scale the span and clamp it within the bounds for the index difference. */
f32 func_L00_0077FD30(s32 a, s32 b, f32 x, f32 y)
{
    s32 d;
    f32 low;
    f32 high;
    const ProfileSpanView *profile;
    f32 scale;

    d = (s32)((u32)a - (u32)b);
    if (d != 0) {
        x = y - x;
        y = 1.0f;
        if (d < 0) {
            y = -1.0f;
        }
        x = x * y;
        profile = (const ProfileSpanView *)&D_001721E0;
        scale = profile->scale;
        high = profile->upper;
        x = (x + scale) / scale;
        low = profile->lower;
    } else {
        x = y - x;
        scale = ((const ProfileSpanView *)&D_001721E0)->scale;
        y = -1.0f;
        x = x / scale;
        high = 1.0f;
        low = y;
    }
    return func_L00_0077A8C0(x, low, high);
}
