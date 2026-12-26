/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00531B80 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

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
