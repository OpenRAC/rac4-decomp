#include "pal/deferred_callback_queue.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* Append a callback, returning zero when the queue is full. */
s32 draw_callback_queue_add(PalDeferredCallback action, void *object, s32 mode)
{
    s32 count = draw_queue_count;
    PalDeferredCallbackEntry *entry;

    if (count >= PAL_DEFERRED_CALLBACK_CAPACITY) {
        return 0;
    }
    draw_queue_count = count + 1;
    entry = &draw_queue[count];
    entry->action = action;
    entry->object = object;
    entry->mode = mode;
    return 1;
}
