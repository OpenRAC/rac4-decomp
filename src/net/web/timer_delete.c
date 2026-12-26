/* cflags: @ee296 -O2 -G0 -fno-align-jumps */
#include "common.h"
#include "names/net.h"

extern s32 web_heap_free(s32);
/* Forward the first argument when bit zero is set. */
void timer_delete(s32 a, s32 b)
{
    if (b & 1) web_heap_free(a);
}
