/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

void libc_memset(void *, s32, s32);
s32 dme_heap_alloc(s32 *);

/* Allocates size bytes into out and clears them. Returns 0, or 0x64 on failure. */
s32 dme_heap_calloc(s32 *out, s64 size) {
    s32 status;

    status = 0x64;
    if (out != NULL) {
        *out = 0;
        status = dme_heap_alloc(out);
        if (status == 0) {
            if (*out != 0) {
                libc_memset((void *)*out, 0, size);
                return 0;
            }
            return 0x64;
        }
    }
    return status;
}
