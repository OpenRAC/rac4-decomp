#include "common.h"
#include "names/levels.h"

void *func_L01_0055DC00(s16);

/* Looks up a record by a 16-bit handle and, when it exists, stores the second argument at its
   offset 0x18. Always returns 1. */
s32 sound_set_pitch(s16 handle, s32 value) {
    u8 *record;

    record = func_L01_0055DC00(handle);
    if (record != NULL) {
        *(s32 *)(record + 0x18) = value;
    }
    return 1;
}
