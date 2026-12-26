/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

// The same dispatcher as `dnas_run_encrypt_schedule_mp` in L00_005645B8.c, over the pass table that follows its table:
// dnas_normalize_code_mp_2 turns the code into up to seven 4-bit steps, and each step runs a pass from `dnas_mp_decrypt_word_ops`.

typedef s32 (*WordPass)(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded);

extern u32 dnas_normalize_code_mp_2(s32 value);
extern WordPass dnas_mp_decrypt_word_ops[];

s32 dnas_run_decrypt_schedule_mp(u32 *start, u32 *end, u32 *base, s32 code, s32 count, s32 *excluded)
{
    s32 steps = dnas_normalize_code_mp_2(code);
    s32 n = (u32)steps >> 28;
    s32 i;

    for (i = 0; i < n; i++) {
        dnas_mp_decrypt_word_ops[(steps >> (i * 4)) & 0xF](start, end, base, count, excluded);
    }
    return 0;
}
