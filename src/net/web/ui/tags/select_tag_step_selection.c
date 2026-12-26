/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char f0[0xc4]; s32 item_count; s32 current_item; } SelectTag;
/* Advance and return the circular position. */
s32 select_tag_step_selection(SelectTag *p, u32 delta)
{
    s32 capacity = p->item_count;
    s32 position = p->current_item;
    position = (s32)((u32)position + (u32)capacity + delta);
    position %= capacity;
    p->current_item = position;
    return p->current_item;
}
