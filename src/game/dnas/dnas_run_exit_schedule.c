/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 dnas_make_exit_schedule_code(s32);
extern s32 (*dnas_exit_step_functions[])(s32, s32, s32, s32, s32);

/* Apply the exit operations for the range from start to end, respecting the
 * offsets relative to base. Return zero. */
s32 dnas_run_exit_schedule(s32 start, s32 end, s32 base, s32 selector, s32 count, s32 offsets)
{
    s32 steps;
    s32 step_count;
    s32 i;

    steps = dnas_make_exit_schedule_code(selector);
    step_count = (u32)steps >> 28;
    for (i = 0; i < step_count; i++) {
        dnas_exit_step_functions[(steps >> (i * 4)) & 0xF](start, end, base, count, offsets);
    }
    return 0;
}
