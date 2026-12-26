#include "common.h"
#include "names/game.h"

extern void *moby_get_damage_vars();
/* Stores a 16-bit value at +0x2C of a moby's damage record, when it has one. */
void moby_set_target_flags(s32 moby, s32 value) {
    void *record;

    record = moby_get_damage_vars();
    if (record != NULL) {
        *(s16 *)((u8 *)record + 0x2C) = value;
    }
}
