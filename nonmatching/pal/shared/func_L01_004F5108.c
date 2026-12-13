/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss. BYTES 24/180 (11 words differ).
 * First differing words at +0x50, +0x54, +0x6C, +0x74.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004F5108 nonmatching/pal/shared/func_L01_004F5108.c --diff
 */
#include "common.h"
extern int func_L01_004F50E0(s32);

u8 func_L01_004F5108(u8 *obj, s32 slot, const s32 *id)
{
    s32 selected = id ? *id : *(s16 *)(obj + ((u32)slot << 1) + 0xC8);
    f32 elapsed;
    s32 outside;
    if (!func_L01_004F50E0(selected)) return 0;
    elapsed = *(f32 *)(obj + ((u32)slot << 2) + 0x2B4);
    if (elapsed > 0.0f) {
        f32 end = *(f32 *)(obj + 0x278 + (u32)slot * 16);
        outside = 1;
        if (!(elapsed + 16.1f < end)) outside = 0;
        if ((u8)outside) return 0;
    }
    return 1;
}
