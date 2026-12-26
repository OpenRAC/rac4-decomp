#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 level_progress_short[];

/* Maps cup (0..4) to a value, then returns whether byte 9 of that 0xC-byte entry is nonzero. */
s32 cup_is_completed(s32 cup) {
    s32 record = -1;
    s32 result;
    switch (cup) {
    case 0:
        record = 0x25;
        break;
    case 1:
        record = 0xF;
        break;
    case 2:
        record = 0x17;
        break;
    case 3:
        record = 0x26;
        break;
    case 4:
        record = 0x27;
        break;
    }
    result = 0;
    if (record > 0) {
        result = level_progress_short[record * 12 + 9] != 0;
    }
    return result;
}
