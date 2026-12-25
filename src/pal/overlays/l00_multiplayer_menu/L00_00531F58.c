/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "menu_record_memory.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    u32 length;
} PalOwnedRecordBuffer;

s32 func_L00_00531F58(PalOwnedRecordBuffer *buffer)
{
    if (buffer == NULL) {
        return 0;
    }
    if (buffer->data != NULL) {
        func_L00_005332F8(buffer->data, 0, buffer->length);
        lib_free(buffer->data);
    }
    return 0;
}
