/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 net_get_clock_ms(u32 *);
/* Forwards the output pointer and status. */
s32 net_session_get_clock_ms(u32 *out)
{
    return net_get_clock_ms(out);
}