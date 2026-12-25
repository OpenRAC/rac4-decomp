/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "menu_record_memory.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    u32 length;
} WipedBuffer;

/* Zeroes and frees the buffer of a pointer and length pair; a null record or buffer is ignored.
   Returns 0. */
s32 func_003FE278__pal(WipedBuffer *buffer)
{
    if (buffer == NULL) {
        return 0;
    }
    if (buffer->data != NULL) {
        func_00403308(buffer->data, 0, buffer->length);
        lib_free(buffer->data);
    }
    return 0;
}
