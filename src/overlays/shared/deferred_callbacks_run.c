#include "deferred_callback_queue.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_005CB580(void);

/* Call each queued handler, then reset the queue. */
void deferred_callbacks_run(void)
{
    s32 i;

    for (i = 0; i < deferred_callback_count; i++) {
        DeferredCallbackEntry *entry = &deferred_callback_queue[i];
        DeferredCallback handler = entry->action;

        if (handler != NULL) {
            handler(entry->object, entry->mode);
        }
    }
    func_005CB580();
}
