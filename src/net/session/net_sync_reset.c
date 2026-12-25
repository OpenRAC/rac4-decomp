/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_memset(void *, s32, s32);
s32 net_clock_get(void *);
extern s32 net_latency_ready[];
extern s32 net_latency_samples[];
extern s32 net_sync_stamp[];

/* Clears the latency ring on the first call and restarts the sync timer. */
void net_sync_reset(void) {
    if (net_latency_ready[0] == 0) {
        libc_memset(net_latency_samples, 0, 0x198);
        net_latency_ready[0] = 1;
    }
    net_clock_get(net_sync_stamp);
}
