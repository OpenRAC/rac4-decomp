/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 http_memory_sink_free(void **);
s32 http_memory_sink_reset();
extern s32 http_memory_sink_vtable[];

/* Destroys a download memory buffer and frees the object when bit 0 of `flags` is set. */
void http_memory_sink_destruct(void **sink, s32 flags) {
    *sink = http_memory_sink_vtable;
    http_memory_sink_reset();
    if (flags & 1) {
        http_memory_sink_free(sink);
    }
}
