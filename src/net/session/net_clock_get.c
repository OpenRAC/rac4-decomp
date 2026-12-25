/* cflags: @ee296 -O2 -G0 */
#include "net_word_pair.h"
#include "names/net.h"

/* Reads the current clock time into output through `net_clock_read`. */
s32 net_clock_get(void *output)
{
    return net_clock_read(output);
}
