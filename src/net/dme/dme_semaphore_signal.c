/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 signal_sema(s32);

/* Returns 2 for null, otherwise maps the helper result to a status. */
s32 dme_semaphore_signal(void *object)
{
    if (object == 0)
        return 2;
    return signal_sema(*(s32 *)((char *)object + 0xC)) == -1 ? 0x384 : 0;
}
