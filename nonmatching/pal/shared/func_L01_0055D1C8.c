/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 72 / disc 76 in all 13 catalogue placements. The only omitted instruction is the
 * NOP at +0x28 between mtc1 and cvt.s.w. The two divide-spacing NOPs are present under EE29-01.
 * There are no relocations. Reproduce with python3 tools/check_func.py --version pal
 * func_L01_0055D1C8 nonmatching/pal/shared/func_L01_0055D1C8.c --diff.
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
