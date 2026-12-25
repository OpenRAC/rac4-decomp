/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Converts the (seconds, microseconds) time at time to microseconds in *out_us. Returns 2 for a NULL
   argument and 0x641 when the seconds would overflow. */
s32 net_time_to_us(u32 *time, s32 *out_us) {
    if (time == 0) {
        return 2;
    }
    if (out_us == 0) {
        return 2;
    }
    if (time[0] >= 0x10C5) {
        return 0x641;
    }
    *out_us = time[0] * 1000000 + time[1];
    return 0;
}
