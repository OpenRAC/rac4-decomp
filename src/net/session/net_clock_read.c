/* cflags: @ee296 -O2 -G0 */
#include "net_word_pair.h"
#include "names/net.h"

extern s32 net_clock_get_uptime(void *output);

/* Reads the current clock time into output through `net_clock_get_uptime`. */
s32 net_clock_read(void *output)
{
    return net_clock_get_uptime(output);
}
