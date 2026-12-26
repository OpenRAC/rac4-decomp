/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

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
    s32 position;
    Source *source;
} Stream;

extern u32 lib_malloc(s32);
extern void mem_move_checked(u32, u32, u32);

/* Drops the bytes already consumed from the stream buffer (allocating 32000 bytes on first use),
   reads more from the source and returns the buffer start and fill. Returns 0 or an error. */
s32 ber_stream_refill(Stream *stream, u32 *cursor, u32 *length)
{
    u32 read_count;
    s32 error;

    if (stream->buffer == 0) {
        stream->buffer = lib_malloc(0x7D00);
        if (stream->buffer == 0) {
            return 0x803;
        }
        *cursor = stream->buffer + 0x7D00;
        stream->filled = 0x7D00;
        stream->capacity = 0x7D00;
        stream->position = 0;
    }
    if (*cursor != stream->buffer) {
        stream->filled -= *cursor - stream->buffer;
        mem_move_checked(stream->buffer, *cursor, stream->filled);
        stream->position = 0;
        if (stream->ended == 0) {
            error = stream->source->operations->read(stream->source, stream->buffer + stream->filled, &read_count,
                                                      stream->capacity - stream->filled);
            if (error != 0) {
                return error;
            }
            stream->filled += read_count;
            if (stream->filled < stream->capacity) {
                stream->ended = 1;
            }
        }
    }
    *cursor = stream->buffer;
    *length = stream->filled;
    return 0;
}
