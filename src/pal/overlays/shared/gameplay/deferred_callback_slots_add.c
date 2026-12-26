#include "common.h"
#include "names/pal/levels.h"

typedef s32 (*Callback)(s32);

/* Place a callback and its argument in the first empty slot. */
s32 deferred_callback_slots_add(Callback *callbacks, s32 *args, s32 count, Callback callback, s32 arg)
{
    s32 slot = 0;

    while (slot < count && callbacks[slot]) {
        slot++;
    }
    if (slot >= count)
        return 0;

    callbacks[slot] = callback;
    args[slot] = arg;
    return 1;
}
