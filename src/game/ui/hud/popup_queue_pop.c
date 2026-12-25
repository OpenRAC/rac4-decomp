#include "common.h"
#include "names/game.h"

/* Remove the next pair from the ring and clear the exhausted flag. */
s32 popup_queue_pop(char *queue, s32 *id_out, s32 *kind_out)
{
    s32 count = *(s32 *)(queue + 0x60), index;
    s32 *x, *y;
    if (!count)
        return 0;
    count--;
    *(s32 *)(queue + 0x60) = count;
    if (!count)
        queue[0x6c] = 0;
    x = (s32 *)(queue + 8);
    y = (s32 *)(queue + 0xc);
    *id_out = *(s32 *)((u32)x + (*(s32 *)(queue + 0x5c) << 3));
    *kind_out = *(s32 *)((u32)y + (*(s32 *)(queue + 0x5c) << 3));
    x += *(s32 *)(queue + 0x5c) * 2;
    *x = -1;
    y += *(s32 *)(queue + 0x5c) * 2;
    *y = -1;
    index = *(s32 *)(queue + 0x5c) + 1;
    *(s32 *)(queue + 0x5c) = index == 10 ? 0 : index;
    return 1;
}
