/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

s32 libc_memset(s32, s32, s32);
s32 dme_buffer_alloc(Type1 *, s32, u16);
/* Allocates an aligned buffer and zeroes size bytes of it. Returns 0, or 0x64 on failure. */
s32 dme_buffer_calloc(Type1 *buffer, s32 size, u16 alignment) {
    s32 status;
    if (buffer != NULL) {
        status = 0x64;
        if (size != 0) {
            buffer->f0 = 0;
            buffer->f4 = 0;
            status = dme_buffer_alloc(buffer, size, alignment);
            if (status == 0) {
                if (buffer->f4 != 0) {
                    libc_memset(buffer->f4, 0, size);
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
