/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD4E0. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 dnas_make_chain_schedule_code(s32);
extern s32 (*dnas_exit_transforms[])(s32, s32, s32, s32, s32);

/* Applies to a code range the transforms that the normalized id `id` lists: the top nibble is
   their number and each lower nibble picks one from the table `dnas_exit_transforms`. Returns 0. */
s32 dnas_block_exit(s32 start, s32 end, s32 base, s32 id, s32 count, s32 offsets)
{
    s32 steps;
    s32 step_count;
    s32 i;

    steps = dnas_make_chain_schedule_code(id);
    step_count = (u32)steps >> 28;
    for (i = 0; i < step_count; i++) {
        dnas_exit_transforms[(steps >> (i * 4)) & 0xF](start, end, base, count, offsets);
    }
    return 0;
}
