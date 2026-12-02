/* cflags: -G0 -malign-jumps=3 */
/* Not matching yet. BYTES 3/196 (2 words differ).
 * Differing instruction offsets include 0x84, 0x88.
 * Reproduce with
 * python tools/check_func.py --version pal func_0051BFA8 nonmatching/pal/game/func_0051BFA8.c --diff
 */
#include "common.h"

extern s32 func_004913B8(s32, s32);
extern f32 func_00454410(f32, f32);
extern f32 func_00520DF8(void *, void *, s32);
extern f32 fabsf(f32);

/* Return 1 when the current state is active and within range of f12. */
s32 func_0051BFA8(u8 *arg0, f32 f12)
{
    f32 d;

    if (((*(s32 *)(*(u8 **)(arg0 + 0x2F00) + 0x1A0) & func_004913B8(1, *(s32 *)(arg0 + 0x2F10))) != 0
         && *(s32 *)(arg0 + 0x2318) != 1
         && *(s32 *)(arg0 + 0x2318) != 0xE
         && *(s32 *)(arg0 + 0x2318) != 0xF)
        || (*(s32 *)(arg0 + 0x1AE0) != 0 && *(s16 *)(arg0 + 0x5F4) != 0)) {
        if (*(u8 *)(arg0 + 0x2659) != 0) {
            d = fabsf(func_00520DF8(arg0, arg0 + 0x2CF0, 0));
        } else {
            d = func_00454410(*(f32 *)(arg0 + 0xB8), *(f32 *)(arg0 + 0x2CE8));
        }
        if (d < f12) {
            return 0;
        }
        return 1;
    }
    return 0;
}
