#include "deferred_callback_queue.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_005BCAE0(void *p, s32 v, s32 n);

/* Empties the deferred callback queue. */
void deferred_callback_queue_reset(void)
{
    func_005BCAE0(deferred_callback_queue, 0, sizeof(deferred_callback_queue));
    deferred_callback_count = 0;
}
