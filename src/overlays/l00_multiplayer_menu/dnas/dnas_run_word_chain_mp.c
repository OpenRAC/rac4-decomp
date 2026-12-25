/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

// The same dispatcher as PAL's func_L00_005645B8 in L00_005645B8.c, over the pass table that follows its table:
// `dnas_normalize_code_mp` turns the code into up to seven 4-bit steps, and each step runs a pass from `dnas_word_passes`.

typedef s32 (*WordPass)(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded);

extern u32 dnas_normalize_code_mp(s32 value);
extern WordPass dnas_word_passes[];

/* Turns code into up to seven 4-bit steps and runs the word pass selected by each step over the
   range. Returns 0. */
s32 dnas_run_word_chain_mp(u32 *start, u32 *end, u32 *base, s32 code, s32 count, s32 *excluded)
{
    s32 steps = dnas_normalize_code_mp(code);
    s32 n = (u32)steps >> 28;
    s32 i;

    for (i = 0; i < n; i++) {
        dnas_word_passes[(steps >> (i * 4)) & 0xF](start, end, base, count, excluded);
    }
    return 0;
}
