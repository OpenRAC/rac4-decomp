/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, f4; } Obj;
s32 dme_heap_alloc(Obj *, u64);
s32 dme_align_pointer(s32 *, s32, u32);
/* Allocates size bytes plus room for alignment, keeping the base in the first word and the
   aligned pointer in the second. Returns 0, or 0x64 for bad input. */
s32 dme_buffer_alloc(Obj *buffer, u32 size, u16 alignment) {
    s32 status;
    if (buffer == 0 || size == 0) {
        return 0x64;
    }
    buffer->f0 = 0;
    buffer->f4 = 0;
    if (alignment >= 2) {
        size += alignment - 1;
        size += alignment - size % alignment;
    }
    status = dme_heap_alloc(buffer, size);
    if (status != 0) {
        return status;
    }
    return dme_align_pointer(&buffer->f4, buffer->f0, alignment);
}
