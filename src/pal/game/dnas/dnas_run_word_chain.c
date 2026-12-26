/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD4E0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 dnas_make_exit_schedule_code(s32);
extern s32 (*dnas_word_chain_steps[])(s32, s32, s32, s32, s32);

/* Normalizes the chain code, then runs the word transforms it names over [start, end): the top
   nibble is how many, and the lower nibbles pick each one from a handler table, lowest first.
   Returns 0. */
s32 dnas_run_word_chain(s32 start, s32 end, s32 base, s32 chain_code, s32 skip_count, s32 skip_offsets)
{
    s32 chain;
    s32 transform_count;
    s32 i;

    chain = dnas_make_exit_schedule_code(chain_code);
    transform_count = (u32)chain >> 28;
    for (i = 0; i < transform_count; i++) {
        dnas_word_chain_steps[(chain >> (i * 4)) & 0xF](start, end, base, skip_count, skip_offsets);
    }
    return 0;
}
