#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern short message_queue[];
extern s32 D_00222010;
extern s32 int_wrap_range(s32 *, s32, s32, s32);

/* Returns the queue position after the current one, wrapping within 0 to 15. */
u32 message_queue_next_index(void)
{
    return int_wrap_range(&D_00222010, message_queue[0] + 1, 0, 0xF);
}
