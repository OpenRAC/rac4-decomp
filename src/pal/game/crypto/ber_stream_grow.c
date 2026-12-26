/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Stream Stream;
typedef struct {
    s32 f0;
    s32 (*read)(Stream *, s32, s32 *, s32);
} BerSourceMethods;
struct Stream {
    BerSourceMethods *vt;
};
typedef struct {
    s32 f0;
    s32 buffer;
    s32 ended;
    u32 capacity;
    u32 filled;
    s32 position;
    Stream *source;
} BerStream;

extern s32 lib_malloc(s32 value);
extern void mem_copy_checked(s32 a0, s32 a1, s32 a2);
extern void lib_free(void *buffer);

/* Reallocates the buffer to n + 0x32 bytes keeping its contents, reads once more from the stream
 * unless it hit the end, and returns the data and its length. */
s32 func_0040E938__pal(BerStream *stream, s32 *data, u32 *length, s32 n)
{
    s32 buffer;
    s32 read_count;
    s32 error;

    if (n == 0) {
        return 0;
    }
    stream->capacity = n + 0x32;
    buffer = lib_malloc(n + 0x32);
    if (buffer == 0) {
        return 0x803;
    }
    mem_copy_checked(buffer, stream->buffer, stream->filled);
    lib_free((void *)stream->buffer);
    stream->buffer = buffer;
    if (stream->ended == 0) {
        error = stream->source->vt->read(stream->source, buffer + stream->filled, &read_count, stream->capacity - stream->filled);
        if (error != 0) {
            return error;
        }
        stream->filled += read_count;
        if (stream->filled < stream->capacity) {
            stream->ended = 1;
        }
    }
    *data = stream->buffer;
    stream->position = 0;
    *length = stream->filled;
    return 0;
}
