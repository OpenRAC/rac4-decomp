/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "menu_record_memory.h"

typedef struct {
    void *data;
    u32 length;
} PalOwnedRecordBuffer;

s32 func_003FE278__pal(PalOwnedRecordBuffer *buffer)
{
    if (buffer == NULL) {
        return 0;
    }
    if (buffer->data != NULL) {
        func_00403308(buffer->data, 0, buffer->length);
        func_00403440(buffer->data);
    }
    return 0;
}
