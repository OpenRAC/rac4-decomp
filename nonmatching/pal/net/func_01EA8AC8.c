/*
 * PAL SCES_532.85 near miss. BYTES 95/172 (30 words differ).
 *
 * The arithmetic and normalized branch destinations agree. The default assembler places
 * padding differently around integer-to-float conversions and divisions. The pinned ee-as
 * artifact was unavailable. The caller supplies an aligned 12-byte record.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01EA8AC8 nonmatching/pal/net/func_01EA8AC8.c --diff
 */
#include "common.h"

void func_01EA8AC8(void *record, u32 duration)
{
    u8 *bytes = record;

    if (duration != 0) {
        f32 counter = (f32)*(u32 *)(bytes + 0);
        f32 elapsed = (f32)duration;
        *(f32 *)(bytes + 4) = counter / (elapsed / 1000.0f);
    } else {
        *(f32 *)(bytes + 4) = 0.0f;
    }

    {
        f32 rate = *(f32 *)(bytes + 4);
        f32 maximum = *(f32 *)(bytes + 8);
        if (maximum < rate) {
            *(f32 *)(bytes + 8) = rate;
        }
    }
    *(u32 *)(bytes + 0) = 0;
}
