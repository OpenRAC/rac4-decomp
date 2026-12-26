/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 net_get_clock_ms(u32 *);
extern u32 net_clock_previous_ms[], net_server_clock[];

/* Add the elapsed ticks to the running total. */
s32 func_01EABC10__pal(u32 *out)
{
    u32 now, delta, result;
    u32 *previous, *total;
    s32 status = net_get_clock_ms(&now);

    previous = net_clock_previous_ms;
    total = net_server_clock;
    delta = now - *previous;
    result = *total + delta;
    *previous = now;
    *total = result;
    *out = result;
    return status;
}
