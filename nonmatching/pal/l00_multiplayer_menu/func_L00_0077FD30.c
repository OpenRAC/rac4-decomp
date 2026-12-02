/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 136/140. The sign test and floating-point division are scheduled differently, and the limit loads are exchanged.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0077FD30 nonmatching/pal/l00_multiplayer_menu/func_L00_0077FD30.c --diff
 */
#include "common.h"

extern u8 D_001721E0[];

f32 func_L00_0077FCA0(f32 value, f32 low, f32 high);

// Scale the float span by the profile constants and clamp it, flipping the sign when the first index is below the second.
f32 func_L00_0077FD30(s32 a, s32 b, f32 x, f32 y) {
    s32 d;
    f32 low;
    f32 high;
    u8 *base;
    f32 scale;

    d = a - b;
    if (d != 0) {
        x = y - x;
        y = 1.0f;
        if (d < 0) {
            y = -1.0f;
        }
        x = x * y;
        base = D_001721E0;
        scale = *(f32 *)(base + 0x1650);
        high = *(f32 *)(base + 0x1658);
        x = (x + scale) / scale;
        low = *(f32 *)(base + 0x1654);
    } else {
        x = y - x;
        scale = *(f32 *)(D_001721E0 + 0x1650);
        y = -1.0f;
        x = x / scale;
        high = 1.0f;
        low = y;
    }
    return func_L00_0077FCA0(x, low, high);
}
