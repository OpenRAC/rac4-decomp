#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct { s32 callback; s32 moby; s8 arg; } DrawCallbackEntry;
extern s32 draw_queue_count;
extern DrawCallbackEntry draw_queue[];
/* Appends a callback, its moby and a byte to the queue of up to 32 entries; the callbacks are
   probably draws run later in the frame. Returns 0 when it is full. */
s32 draw_callback_queue_add(s32 callback, s32 moby, s32 arg)
{
    s32 i = draw_queue_count;
    DrawCallbackEntry *e;
    if (i >= 0x20) {
        return 0;
    }
    e = &draw_queue[i];
    draw_queue_count = i + 1;
    e->callback = callback;
    e->moby = moby;
    e->arg = arg;
    return 1;
}
