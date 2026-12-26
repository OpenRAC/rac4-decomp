/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, u32);
/* Clear the buffer and its following word. */
void *ui_factory_registry_init(char *p)
{
    void *result = libc_memset(p, 0, 0x200);
    *(s32 *)(p + 0x200) = 0;
    return result;
}
