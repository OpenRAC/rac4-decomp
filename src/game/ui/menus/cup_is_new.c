#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 cup_get_level(s32);
extern u8 level_progress_short[];

// Returns 0 if `cup_get_level` gives a value not above zero; otherwise bit 2 of the byte at offset 8 of the 0xC-byte entry, inverted.
s32 cup_is_new(s32 cup) {
    s32 record;
    s32 result;
    s32 byte;

    record = cup_get_level(cup);
    result = 0;
    if (record > 0) {
        byte = level_progress_short[record * 0xC + 8];
        result = ((byte >> 2) & 1) ^ 1;
    }
    return result;
}
