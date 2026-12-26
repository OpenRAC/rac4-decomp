/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 delete_sema(s32);

/* Returns 2 for null, otherwise maps the helper result to a status. */
s32 dme_semaphore_delete(void *object)
{
    if (object == 0)
        return 2;
    return delete_sema(*(s32 *)((char *)object + 0xC)) == -1 ? 0x384 : 0;
}
