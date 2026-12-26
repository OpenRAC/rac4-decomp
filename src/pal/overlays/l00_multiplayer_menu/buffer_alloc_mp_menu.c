/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct BufferRecord {
    s32 buffer;
    s32 length;
} BufferRecord;

extern s32 lib_malloc(s32 size);

/* Allocate and record a byte-counted buffer. */
s32 buffer_alloc_mp_menu(BufferRecord *record, s32 unused, const u8 *input)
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
