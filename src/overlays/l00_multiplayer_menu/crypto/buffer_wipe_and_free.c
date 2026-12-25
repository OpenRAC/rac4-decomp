/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00531F58 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "menu_record_memory.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    void *data;
    u32 length;
} WipedBuffer;

/* Zeroes and frees the buffer of a pointer and length pair; a null record or buffer is ignored.
   Returns 0. */
s32 buffer_wipe_and_free(WipedBuffer *buffer)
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
