/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct NetQueue NetQueue;
struct NetQueue {
    s32 f0;
    char _p4[0x4];
    s32 f8;
};

s32 libc_memset(void *, s32, s32);
s32 net_queue_free_all();

/* Frees all nodes of the queue `queue`, decrements the count at the start of its pool and clears
   the queue. */
void net_queue_destroy(NetQueue *queue) {
    s32 *pool_count;

    if ((queue != NULL) && (queue->f8 != NULL) && (queue->f0 != 0)) {
        net_queue_free_all();
        pool_count = queue->f8;
        *pool_count -= 1;
        libc_memset(queue, 0, 0x10);
    }
}
