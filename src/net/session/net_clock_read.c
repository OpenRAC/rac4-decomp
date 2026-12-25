/* cflags: @ee296 -O2 -G0 */
#include "net_word_pair.h"
#include "names/net.h"

extern s32 func_01EAB6A8(void *output);

/* Reads the current clock time into output through func_01EAB6A8. */
s32 net_clock_read(void *output)
{
    return func_01EAB6A8(output);
}
