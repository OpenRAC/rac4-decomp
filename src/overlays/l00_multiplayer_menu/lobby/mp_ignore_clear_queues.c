#include "common.h"
#include "names/levels.h"

// Call `mp_ignore_recycle_queue` for arg1 and for arg1 + 0xC.

extern void mp_ignore_recycle_queue(s32 arg0, u8 *arg1);

void mp_ignore_clear_queues(s32 pool, u8 *queues) {
    mp_ignore_recycle_queue(pool, queues);
    mp_ignore_recycle_queue(pool, queues + 0xC);
}
