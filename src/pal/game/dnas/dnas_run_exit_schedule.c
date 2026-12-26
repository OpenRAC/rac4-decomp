/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

#include "pal/block_relocation.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action dnas_exit_step_functions[];
extern s32 dnas_make_exit_schedule_code(u32);

s32 dnas_run_exit_schedule(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload)
{
    s32 i;
    s32 actions = dnas_make_exit_schedule_code(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        dnas_exit_step_functions[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
