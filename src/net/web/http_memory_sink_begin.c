/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 status;
    s32 buffer;
    s32 capacity;
    s32 content_kind;
    s32 length;
    s32 heap;
    s32 default_capacity;
} HttpMemorySink;

extern s32 http_memory_sink_file_name[];
extern void libc_memset(void *, s32, s32);
extern s32 heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);

/* Starts a response with HTTP status `arg3`: unless it is 302 (redirect), allocates a zeroed
   buffer of `arg4` bytes, or of the default capacity when that is 0. Returns 0. */
s32 http_memory_sink_begin(HttpMemorySink *sink, s32 arg1, s32 kind, s32 status, s32 content_length) {
    s32 capacity;

    sink->content_kind = kind;
    sink->status = status;
    if (status != 0x12E) {
        if (sink->buffer != 0) {
            assert_fail(http_memory_sink_file_name, 0xF1);
        }
        if (sink->length != 0) {
            assert_fail(http_memory_sink_file_name, 0xF2);
        }
        capacity = content_length;
        if (capacity == 0) {
            capacity = sink->default_capacity;
        }
        sink->capacity = capacity;
        sink->buffer = heap_alloc(sink->heap, capacity, 4, 0xFA, http_memory_sink_file_name);
        libc_memset((void *)sink->buffer, 0, capacity);
    }
    sink->length = 0;
    return 0;
}
