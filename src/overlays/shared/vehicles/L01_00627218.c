#include "common.h"

void *func_L01_0055DC00(s16);

/* Looks up a record by a 16-bit handle and, when it exists, stores the second argument at its
   offset 0x18. Always returns 1. */
s32 func_L01_00627218(s16 handle, s32 value) {
    u8 *record;

    record = func_L01_0055DC00(handle);
    if (record != NULL) {
        *(s32 *)(record + 0x18) = value;
    }
    return 1;
}
