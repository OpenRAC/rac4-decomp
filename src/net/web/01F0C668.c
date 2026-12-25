/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Type1;

extern s32 http_memory_sink_file_name[];
extern void libc_memset(void *, s32, s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);

/* Starts a response with HTTP status `arg3`: unless it is 302 (redirect), allocates a zeroed
   buffer of `arg4` bytes, or of the default capacity when that is 0. Returns 0. */
s32 func_01F0C668(Type1 *sink, s32 arg1, s32 kind, s32 status, s32 content_length) {
    s32 capacity;

    sink->f10 = kind;
    sink->f4 = status;
    if (status != 0x12E) {
        if (sink->f8 != 0) {
            assert_fail(http_memory_sink_file_name, 0xF1);
        }
        if (sink->f14 != 0) {
            assert_fail(http_memory_sink_file_name, 0xF2);
        }
        capacity = content_length;
        if (capacity == 0) {
            capacity = sink->f1C;
        }
        sink->fC = capacity;
        sink->f8 = func_01EF04A4(sink->f18, capacity, 4, 0xFA, http_memory_sink_file_name);
        libc_memset((void *)sink->f8, 0, capacity);
    }
    sink->f14 = 0;
    return 0;
}
