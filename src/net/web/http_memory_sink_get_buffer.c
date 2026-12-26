/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

// Computes a start/end pair into a 12-byte packet and copies that packet to the global `http_memory_sink_last_span`.
typedef struct {
    s32 f0;
    s32 f4;
    s32 buffer;
    s32 capacity;
    s32 f10;
    s32 length;
} HttpMemorySink;

typedef struct {
    s32 address;
    s32 size;
    s32 f8;
} HttpBufferSpan;

typedef struct {
    u64 f0 __attribute__((packed));
    s32 f8;
} Type2;

extern Type2 http_memory_sink_last_span;

/* Returns through `span` the free space of the download buffer and also copies that record to a
   global. Returns 1. */
s32 http_memory_sink_get_buffer(HttpMemorySink *sink, void *arg1, HttpBufferSpan *span) {
    s32 used;
    s32 data;
    s32 capacity;

    used = sink->length;
    data = sink->buffer;
    capacity = sink->capacity;
    span->address = data + used;
    span->size = capacity - used;
    http_memory_sink_last_span = *(Type2 *)span;
    return 1;
}
