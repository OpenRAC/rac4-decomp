#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 cup_get_level(s32);
extern u8 level_progress_short[];

// Returns 1 if `cup_get_level` gives a negative value; otherwise bit 1 of the byte at offset 8 of the 0xC-byte entry, inverted.
s32 cup_is_locked(s32 cup) {
    s32 record;
    s32 locked;
    s32 byte;

    record = cup_get_level(cup);
    locked = 1;
    if (record >= 0) {
        byte = level_progress_short[record * 0xC + 8];
        locked = ((byte >> 1) & 1) ^ 1;
    }
    return locked;
}
