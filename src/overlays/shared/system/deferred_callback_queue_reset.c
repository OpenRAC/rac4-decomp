#include "deferred_callback_queue.h"
#include "names/levels.h"

extern void func_005BCAE0(void *p, s32 v, s32 n);

/* Empties the deferred callback queue. */
void deferred_callback_queue_reset(void)
{
    func_005BCAE0(D_00244F00, 0, sizeof(D_00244F00));
    D_00222380 = 0;
}
