#include "common.h"
#include "names/levels.h"

// Call `mp_clan_member_recycle_queue` for arg1 and for arg1 + 0xC.

extern void mp_clan_member_recycle_queue(s32 arg0, u8 *arg1);

/* Recycles the entries of both queues of a double-buffered list into its pool. */
void mp_clan_member_recycle_queues(s32 pool, u8 *queues) {
    mp_clan_member_recycle_queue(pool, queues);
    mp_clan_member_recycle_queue(pool, queues + 0xC);
}
