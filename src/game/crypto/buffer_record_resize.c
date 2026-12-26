/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 h; s32 size; void (*release)(s32); } BufferRecord;
void mem_set_checked(s32, s32, s32);
s32 lib_realloc(s32, s32);
/* Runs the record's callback on its buffer, then wipes the buffer and resizes it to size bytes when
   the size changes. Returns 0, or 0x206 when the resize fails. */
s32 buffer_record_resize(BufferRecord *record, s32 size) {
    s32 buffer;
    if (record->release != 0) {
        record->release(record->h);
    }
    if (record->size == size) {
        return 0;
    }
    mem_set_checked(record->h, 0, record->size);
    buffer = lib_realloc(record->h, size);
    record->h = buffer;
    if (buffer == 0) {
        record->size = 0;
        return 0x206;
    }
    record->size = size;
    return 0;
}
