/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
extern s32 net_get_clock_ms(u32 *);
/* Reads and returns the timer value. */
s32 func_01EA0BD0(void)
{
    u32 val;
    net_get_clock_ms(&val);
    return (s32)val;
}