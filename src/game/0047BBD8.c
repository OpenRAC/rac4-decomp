#include "pal/object_data.h"

/* As func_004765B0, for word 0xC of the data block. */
s32 func_0047BBD8(PalObject *object) {
    if (object == NULL) {
        return 0;
    }
    if (object->data == NULL) {
        return 0;
    }
    if (object->flags & 0x20) {
        return (s32)object->data[3];
    }
    return 0;
}
