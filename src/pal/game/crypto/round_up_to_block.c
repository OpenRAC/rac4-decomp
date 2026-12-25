/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Rounds length up to a multiple of the block size held in *block and stores it in *rounded. Returns
   0. */
s32 round_up_to_block(u32 *block, u32 *rounded, u32 length)
{
    u32 size = *block;

    if (length % size != 0) {
        length += size - length % size;
    }
    *rounded = length;
    return 0;
}
