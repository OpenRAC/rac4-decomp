/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    void *f8;
    char _pC[0x8];
    s32 f14;
    char _p18[0x8];
    s32 f20;
};

void assert_fail(void *, s32);
extern s32 http_memory_sink_file_name[];
/* Returns the buffer's data through `out_data` and its length through `out_length`, asserting that the
   download is done. Returns 1 when there is data. */
s32 http_memory_sink_get_result(Type1 *sink, void **out_data, u32 *out_length) {
    *out_data = sink->f8;
    if (sink->f20 == 0) {
        assert_fail(http_memory_sink_file_name, 0x148);
    }
    *out_length = sink->f14;
    return sink->f8 != 0;
}
