/* PAL SCES_532.85 near miss.
 * SIZE ours 68 / disc 76. Only two spacing NOPs before div.s remain missing in all 13 PAL placements.
 * Clamps the duration to 2 through 255 and stores it and its reciprocal. A diagnostic comparison omitting
 * only the retail NOPs at +0x38 and +0x3C matches all other instructions. The 72-byte older draft used
 * another scheduling profile. There are no relocations.
 * Run python3 tools/check_func.py --version pal func_L01_0055D1C8
 * nonmatching/pal/shared/func_L01_0055D1C8.c --diff from the official clone.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x34];
    s32 duration;
    u8 pad38[0x18];
    f32 reciprocal;
} TimedTransition;

void func_L01_0055D1C8(void *unused, TimedTransition **transition, s32 duration)
{
    s32 capped = duration < 256 ? duration : 255;
    s32 count = capped > 1 ? capped : 2;
    TimedTransition *data;

    data = *transition;
    data->duration = count;
    data->reciprocal = 1.0f / (f32)count;
}
