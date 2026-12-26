#include "common.h"
#include "names/net.h"

typedef struct DmeBuffer DmeBuffer;
struct DmeBuffer {
    s32 base;
    s32 data;
};

s32 dme_heap_free(void *);

/* Frees the base of a buffer and clears both pointers. Returns 0, or 0x64 for a null buffer. */
s32 dme_buffer_free(DmeBuffer *buffer) {
    s32 status;

    status = 0x64;
    if (buffer != NULL) {
        if (buffer->base != 0) {
            status = dme_heap_free(buffer);
            if (status == 0) {
                buffer->base = 0;
                goto block_4;
            }
        } else {
block_4:
            buffer->data = 0;
            status = 0;
        }
    }
    return status;
}
