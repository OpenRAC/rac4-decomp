/* cflags: -mno-split-addresses */
#include "net_allocator.h"
#include "names/net.h"

typedef struct HttpMemorySink HttpMemorySink;
struct HttpMemorySink {
    char _p0[0x18];
    s32 heap;
};


/* Frees the download memory buffer object to its heap. */
void http_memory_sink_free(HttpMemorySink *sink) {
    heap_free(sink->heap, (s32)sink);
}
