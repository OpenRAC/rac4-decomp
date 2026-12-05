/* PAL SCES_532.85 near miss.
 * SIZE 228/264. The loop omits the retail branch-likely structure and the two nops before division.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_004B9D48 nonmatching/pal/l08_mining_facility/func_L08_004B9D48.c --diff
 */
#include "common.h"

extern s32 func_L08_00675F18(s32 id, s32 *out);

/* Min or max of 1 - (num/den) over the first four state words. */
f32 func_L08_004B9D48(u8 *obj) {
    u8 *state;
    s32 *slot;
    s32 i;
    s32 id;
    s32 numer;
    s32 denom;
    f32 best;
    f32 ratio;

    state = *(u8 **)(obj + 0xAC);
    best = 0.0f;
    if (state[0x10] != 0) {
        best = 1.0f;
    }
    slot = (s32 *)state;
    for (i = 3; i >= 0; i--) {
        id = *slot;
        if (id != -1) {
            numer = func_L08_00675F18(id, &denom);
            if (denom != 0) {
                ratio = 1.0f - ((f32)numer / (f32)denom);
                if (state[0x10] != 0) {
                    if (ratio < best) {
                        best = ratio;
                    }
                } else if (best < ratio) {
                    best = ratio;
                }
            }
        }
        slot += 1;
    }
    return best;
}
