#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

s32 dme_heap_free(void *);

/* Frees the base of a buffer and clears both pointers. Returns 0, or 0x64 for a null buffer. */
s32 dme_buffer_free(Type1 *buffer) {
    s32 status;

    status = 0x64;
    if (buffer != NULL) {
        if (buffer->f0 != 0) {
            status = dme_heap_free(buffer);
            if (status == 0) {
                buffer->f0 = 0;
                goto block_4;
            }
        } else {
block_4:
            buffer->f4 = 0;
            status = 0;
        }
    }
    return status;
}
