#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_005BD3C0(s32);

/* If func_L00_005BD3C0 finds the record for the id, stores the value in its halfword at +0xC.
   Returns 1. */
s32 sound_set_volume(s16 id, s32 value) {
    u8 *record;

    record = func_L00_005BD3C0(id);
    if (record != NULL) {
        *(u16 *)(record + 0xC) = value;
    }
    return 1;
}
