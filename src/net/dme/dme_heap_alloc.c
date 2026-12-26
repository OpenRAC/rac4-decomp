/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*dme_allocate_hook)();
extern s32 libc_malloc(s32 id);

/* Allocates size bytes into out through the installed hook or the runtime heap. Returns 0, or
   0x64 on failure. */
s32 dme_heap_alloc(s32 *out, s64 size)
{
    s32 pointer;

    if (dme_allocate_hook == 0) {
        pointer = libc_malloc((s32)size);
        *out = pointer;
        if (pointer != 0) {
            goto zero;
        }
        return 0x64;
    }
    pointer = dme_allocate_hook((s32)size);
    *out = pointer;
    if (pointer == 0) {
        return 0x64;
    }
zero:
    return 0;
}
