#include "deferred_callback_queue.h"

/* Append a callback, returning zero when the queue is full. */
s32 func_L01_005767F8(DeferredCallback action, void *object, s32 mode)
{
    s32 count = D_00222380;
    DeferredCallbackEntry *entry;

    if (count >= DEFERRED_CALLBACK_CAPACITY) {
        return 0;
    }
    D_00222380 = count + 1;
    entry = &D_00244F00[count];
    entry->action = action;
    entry->object = object;
    entry->mode = mode;
    return 1;
}
