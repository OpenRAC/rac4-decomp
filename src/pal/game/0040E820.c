/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Source Source;

typedef struct {
    char _p0[4];
    s32 (*read)(Source *, u32, u32 *, u32);
} SourceOperations;

struct Source {
    SourceOperations *operations;
};

typedef struct {
    char _p0[4];
    u32 buffer;
    s32 ended;
    u32 capacity;
    u32 filled;
    s32 f14;
    Source *source;
} Stream;

extern u32 func_004033B0(s32);
extern void func_00403358(u32, u32, u32);

s32 func_0040E820__pal(Stream *stream, u32 *cursor, u32 *length)
{
    u32 count;
    s32 result;

    if (stream->buffer == 0) {
        stream->buffer = func_004033B0(0x7D00);
        if (stream->buffer == 0) {
            return 0x803;
        }
        *cursor = stream->buffer + 0x7D00;
        stream->filled = 0x7D00;
        stream->capacity = 0x7D00;
        stream->f14 = 0;
    }
    if (*cursor != stream->buffer) {
        stream->filled -= *cursor - stream->buffer;
        func_00403358(stream->buffer, *cursor, stream->filled);
        stream->f14 = 0;
        if (stream->ended == 0) {
            result = stream->source->operations->read(stream->source, stream->buffer + stream->filled, &count,
                                                      stream->capacity - stream->filled);
            if (result != 0) {
                return result;
            }
            stream->filled += count;
            if (stream->filled < stream->capacity) {
                stream->ended = 1;
            }
        }
    }
    *cursor = stream->buffer;
    *length = stream->filled;
    return 0;
}
