/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

typedef struct HttpMemorySink HttpMemorySink;
struct HttpMemorySink {
    char _p0[0x4];
    s32 status;
    s32 buffer;
    s32 capacity;
    s32 content_kind;
    s32 length;
    s32 heap;
    char _p1C[0x4];
    s32 is_done;
};

s32 heap_free(s32, s32);

/* Resets the download buffer: status 500, data freed, sizes and done flag cleared. */
void http_memory_sink_reset(HttpMemorySink *sink) {
    s32 data;

    sink->status = 0x1F4;
    data = sink->buffer;
    if (data != 0) {
        heap_free(sink->heap, data);
        sink->buffer = 0;
    }
    sink->capacity = 0;
    sink->content_kind = 0;
    sink->length = 0;
    sink->is_done = 0;
}
