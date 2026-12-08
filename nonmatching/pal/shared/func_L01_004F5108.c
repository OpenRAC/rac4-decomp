/* PAL SCES_532.85 near miss.
 * SIZE ours 176 / disc 180 at all 12 placements. Restores the full-word explicit ID, signed fallback ID and floating-point timing test. The mapped predicate resolves in all copies; FP registers and the branch-likely result join remain different.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004F5108
 * nonmatching/pal/shared/func_L01_004F5108.c --diff
 */
#include "common.h"

extern s32 func_L01_004F3100(s32 id);

/* Check the optional id and the remaining per-slot timing window. */
s32 func_L01_004F5108(u8 *object, s32 slot, const s32 *id)
{
    s32 selected;

    if (id != NULL) {
        selected = *id;
    } else {
        selected = *(s16 *)(object + ((u32)slot << 1) + 0xC8);
    }
    if (func_L01_004F3100(selected) == 0) return 0;
    {
        f32 elapsed = *(f32 *)(object + ((u32)slot << 2) + 0x2B4);

        if (0.0f < elapsed) {
            f32 end = *(f32 *)(object + 0x278 + 0x10U * (u32)slot);
            u8 outside = 1;

            if (elapsed + 16.1f < end) goto check;
            outside = 0;
check:
            if (outside) return 0;
        }
    }
    return 1;
}
