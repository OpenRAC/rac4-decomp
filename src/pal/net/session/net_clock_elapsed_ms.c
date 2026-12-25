/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

extern s32 net_clock_ms_since(void *time, u32 *elapsed);

/* Forwards its arguments to `net_clock_ms_since`, giving the milliseconds elapsed since a timestamp. */
s32 net_clock_elapsed_ms(void *time, u32 *elapsed)
{
    return net_clock_ms_since(time, elapsed);
}
