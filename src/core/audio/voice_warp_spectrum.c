/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/core.h"

/* Resamples a 256-bin spectrum from source into dest on a warped frequency scale. */
void voice_warp_spectrum(s32 source, s32 dest) {
    f32 *dst;
    s32 i;
    u32 calc;
    u32 position;

    dst = (f32 *)(dest + 0x3FC);
    position = 0xA280;
    i = 0xFF;

    do {
        position = (u32)position - 0xA2;
        calc = (u32)(((position >> 8) + 0x41) * (u32)i);
        i -= 1;
        calc = (u32)((calc + 0xD1) >> 8);
        *dst = *(f32 *)(((s32)(calc + 0x1D) << 2) + source);
        dst -= 1;
    } while ((u32)i >= 0x57U);

    position = 0x457D;
    i = 0x57;

    do {
        position = (u32)position - 0xCB;
        i -= 1;
        *dst = *(f32 *)((s32)((position >> 8) << 2) + source);
        dst -= 1;
    } while (i != 0);
}
