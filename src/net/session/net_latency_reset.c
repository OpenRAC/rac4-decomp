/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern char net_latency_samples[], net_sync_stamp[];
extern s32 net_clock_previous_ms[], net_server_clock[];
/* Clears global buffers and counters. */
s32 net_latency_reset(void)
{
    libc_memset(net_latency_samples,0,0x198);
    libc_memset(net_sync_stamp,0,8);
    net_clock_previous_ms[0]=0;
    net_server_clock[0]=0;
    return 0;
}
