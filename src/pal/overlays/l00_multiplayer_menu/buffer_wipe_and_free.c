/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "menu_record_memory.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    void *data;
    u32 length;
} PalOwnedRecordBuffer;

s32 buffer_wipe_and_free(PalOwnedRecordBuffer *buffer)
{
    if (buffer == NULL) {
        return 0;
    }
    if (buffer->data != NULL) {
        mem_set_checked_mp_menu(buffer->data, 0, buffer->length);
        lib_free(buffer->data);
    }
    return 0;
}
