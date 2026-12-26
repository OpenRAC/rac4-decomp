/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct HttpMemorySink HttpMemorySink;
struct HttpMemorySink {
    char _p0[0x8];
    s32 buffer;
    char _pC[0x4];
    s32 content_kind;
    s32 length;
    char _p18[0x8];
    s32 is_done;
};

s32 func_01F06FB4(s32, s32, s32);

/* Marks the download done, first processing the data when its kind is 1, 2 or 3. */
void http_memory_sink_finish(HttpMemorySink *sink) {
    s32 kind;

    kind = sink->content_kind;
    if ((u32) (kind - 1) < 3U) {
        func_01F06FB4(sink->buffer, sink->length, kind);
    }
    sink->is_done = 1;
}
