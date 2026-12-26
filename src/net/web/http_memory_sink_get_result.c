/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpMemorySink HttpMemorySink;
struct HttpMemorySink {
    char _p0[0x8];
    void *buffer;
    char _pC[0x8];
    s32 length;
    char _p18[0x8];
    s32 is_done;
};

void assert_fail(void *, s32);
extern s32 http_memory_sink_file_name[];
/* Returns the buffer's data through `out_data` and its length through `out_length`, asserting that the
   download is done. Returns 1 when there is data. */
s32 http_memory_sink_get_result(HttpMemorySink *sink, void **out_data, u32 *out_length) {
    *out_data = sink->buffer;
    if (sink->is_done == 0) {
        assert_fail(http_memory_sink_file_name, 0x148);
    }
    *out_length = sink->length;
    return sink->buffer != 0;
}
