#include "deferred_callback_queue.h"

extern void func_005CB580(void);

/* Call each queued handler, then reset the queue. */
void func_L00_005CB508(void)
{
    s32 i;

    for (i = 0; i < D_00222380; i++) {
        DeferredCallbackEntry *entry = &D_00244F00[i];
        DeferredCallback handler = entry->action;

        if (handler != NULL) {
            handler(entry->object, entry->mode);
        }
    }
    func_005CB580();
}
