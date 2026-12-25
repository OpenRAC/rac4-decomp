/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct BufferRecord {
    s32 buffer;
    s32 length;
} BufferRecord;

extern s32 lib_malloc(s32 size);

/* Allocate and record a byte-counted buffer. */
s32 func_003FDEA0__pal(BufferRecord *record, s32 unused, const u8 *input)
{
    u8 size = *input;
    s32 buffer = lib_malloc(size);

    record->buffer = buffer;
    if (buffer) {
        record->length = size;
        return 0;
    }
    return 16;
}
