/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Converts the (seconds, microseconds) time at time to milliseconds in *out_ms. Returns 2 for a
   NULL argument and 0x641 when the seconds would overflow. */
s32 net_time_to_ms(u32 *time, u32 *out_ms)
{
    u32 seconds;

    if (time == NULL) {
        return 2;
    }
    if (out_ms == NULL) {
        return 2;
    }
    seconds = time[0];
    if (seconds > 0x418935) {
        return 0x641;
    }
    *out_ms = seconds * 0x3E8 + time[1] / 1000;
    return 0;
}
