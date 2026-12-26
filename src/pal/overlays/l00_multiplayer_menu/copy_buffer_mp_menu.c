/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 source;
    s32 destination;
    u8 pad08[4];
    s32 size;
} CopyRecord;

extern void mem_copy_checked_mp_menu(s32 destination, s32 source, s32 size);

/* Copies the data described by an entry and returns status zero. */
s32 copy_buffer_mp_menu(const CopyRecord *record)
{
    mem_copy_checked_mp_menu(record->destination, record->source, record->size);
    return 0;
}
