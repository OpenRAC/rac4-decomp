/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00531F58 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "menu_record_memory.h"

typedef struct {
    void *data;
    u32 length;
} PalOwnedRecordBuffer;

s32 func_L00_00531A58(PalOwnedRecordBuffer *buffer)
{
    if (buffer == NULL) {
        return 0;
    }
    if (buffer->data != NULL) {
        func_L00_005332F8(buffer->data, 0, buffer->length);
        func_00403440(buffer->data);
    }
    return 0;
}
