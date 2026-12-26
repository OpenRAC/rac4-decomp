/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpMemorySink HttpMemorySink;
struct HttpMemorySink {
    void *vtable;
    char _p4[0x4];
    s32 buffer;
    char _pC[0xC];
    s32 heap;
    s32 default_capacity;
};

s32 assert_fail(void *, s32);
s32 http_memory_sink_reset(void *);
extern s32 http_memory_sink_vtable[];
extern s32 http_memory_sink_file_name[];

/* Constructs a memory buffer for a download, using heap `heap` and default capacity `default_capacity`. */
void http_memory_sink_construct(HttpMemorySink *sink, s32 heap, s32 default_capacity) {
    sink->default_capacity = default_capacity;
    sink->vtable = http_memory_sink_vtable;
    if (heap == 0) {
        assert_fail(http_memory_sink_file_name, 0x61);
    }
    sink->heap = heap;
    sink->buffer = 0;
    http_memory_sink_reset(sink);
}
