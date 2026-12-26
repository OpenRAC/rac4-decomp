/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
extern s32 net_get_clock_ms(u32 *);
/* Reads and returns the timer value. */
s32 dme_get_clock_ms(void)
{
    u32 val;
    net_get_clock_ms(&val);
    return (s32)val;
}