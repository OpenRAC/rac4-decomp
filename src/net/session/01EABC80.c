/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern char net_latency_samples[], net_sync_stamp[];
extern s32 D_00168BA4[], net_server_clock[];
/* Clears global buffers and counters. */
s32 func_01EABC80(void)
{
    libc_memset(net_latency_samples,0,0x198);
    libc_memset(net_sync_stamp,0,8);
    D_00168BA4[0]=0;
    net_server_clock[0]=0;
    return 0;
}
