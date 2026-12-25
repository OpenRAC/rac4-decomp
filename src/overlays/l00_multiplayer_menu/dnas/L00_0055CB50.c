/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_normalize_code_mp(s32);
extern s32 (*D_004A9AA0[])(s32, s32, s32, s32, s32);

/* Apply the exit operations for the range from start to end, respecting the
 * offsets relative to base. Return zero. */
s32 func_L00_0055CB50(s32 start, s32 end, s32 base, s32 selector, s32 count, s32 offsets)
{
    s32 steps;
    s32 step_count;
    s32 i;

    steps = dnas_normalize_code_mp(selector);
    step_count = (u32)steps >> 28;
    for (i = 0; i < step_count; i++) {
        D_004A9AA0[(steps >> (i * 4)) & 0xF](start, end, base, count, offsets);
    }
    return 0;
}
