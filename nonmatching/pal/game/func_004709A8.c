/* cflags: -O1 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 15/40 (9 words differ). The packed load uses lw instead of lwu and the temporaries use different
 * registers. All 16 PAL placements are byte-identical and have no relocations.
 * Improves the prior 22/40. The load, shift and mask, three stores and return are in retail order. The return
 * delay writes the third color byte.
 * Run python3 tools/check_func.py --version pal func_004709A8
 * nonmatching/pal/game/func_004709A8.c --diff.
 */
#include "common.h"

typedef struct Type1 {
    u8 pad[0x3C];
    u32 f3C;
} Type1;

/* Read the red, green and blue bytes from the packed color word. */
void func_004709A8(const u8 *object, u32 *red, u32 *green, u32 *blue)
{
    const Type1 *entry = (const Type1 *)object;

    u32 packed = entry->f3C;
    u32 shiftedGreen = packed >> 8;
    u32 redValue = packed & 0xFF;
    u32 shiftedBlue = packed >> 16;

    *red = redValue;
    *green = shiftedGreen & 0xFF;
    *blue = shiftedBlue & 0xFF;
}
