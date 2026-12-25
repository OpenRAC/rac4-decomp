/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 rt_traffic_stats[];
extern void rt_update_traffic_rates(void *);
extern s32 libc_memcpy(void *, const void *, s32);

/* Updates the traffic rates and copies the 0x38-byte statistics block to out. */
s32 rt_socket_statistics(void *out)
{
    rt_update_traffic_rates(out);
    return libc_memcpy(out, rt_traffic_stats, 0x38);
}
