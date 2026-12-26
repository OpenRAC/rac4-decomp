#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

void *sound_from_handle(s16);

/* Looks up a record by a 16-bit handle and, when it exists, stores the second argument at its
   offset 0x18. Always returns 1. */
s32 sound_set_pitch(s16 handle, s32 value) {
    void *record;

    record = sound_from_handle(handle);
    if (record != NULL) {
        (*(s32 *)((s8 *)(record) + (0x18))) = value;
    }
    return 1;
}
