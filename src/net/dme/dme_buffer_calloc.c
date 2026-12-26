/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct DmeBuffer DmeBuffer;
struct DmeBuffer {
    s32 base;
    s32 data;
};

s32 libc_memset(s32, s32, s32);
s32 dme_buffer_alloc(DmeBuffer *, s32, u16);
/* Allocates an aligned buffer and zeroes size bytes of it. Returns 0, or 0x64 on failure. */
s32 dme_buffer_calloc(DmeBuffer *buffer, s32 size, u16 alignment) {
    s32 status;
    if (buffer != NULL) {
        status = 0x64;
        if (size != 0) {
            buffer->base = 0;
            buffer->data = 0;
            status = dme_buffer_alloc(buffer, size, alignment);
            if (status == 0) {
                if (buffer->data != 0) {
                    libc_memset(buffer->data, 0, size);
                    return 0;
                }
                goto fail;
            }
        }
        return status;
    }
fail:
    return 0x64;
}
