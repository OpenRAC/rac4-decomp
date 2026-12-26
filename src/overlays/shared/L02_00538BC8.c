#include "common.h"
#include "names/level_02.h"
#include "names/resident_data.h"

typedef struct Slot {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
} Slot;

typedef struct Inf {
    u8 pad0[0x24];
    s32 x24;
    s32 x28;
    u8 pad2C[5];
    u8 x31[0x27];
    u8 x58[1];
} Inf;

typedef struct Stats {
    s32 x0;
    u8 pad4[8];
    s32 xC;
    u8 pad10[2];
    u16 x12;
    u8 pad14[4];
    s32 x18;
    u8 pad1C[5];
    u8 x21;
    u8 x22;
    u8 x23;
    u8 x24;
    u8 x25;
    u8 pad26[0x10];
    s16 x36;
} Stats;

extern u8 D_001F8878[];
extern Stats D_00171BC0;
extern s32 current_level;
// Initial value from level 01; the other levels sharing this code hold 0 at this address.
s32 current_challenge_id = -1;


/* Check whether the current level and challenge slot allow the state change. */
s32 func_L02_00538BC8(void)
{
    s32 level = current_level;

    if (level == 1 || level == 0x15) {
        s32 slot = current_challenge_id;

        if (slot == 0xD || slot == 0x11 || slot == 0x15 || slot == 0x1C) {
            return 1;
        }
        return 0;
    }
    if (level == 0xF || level == 0x23) {
        return 0;
    }
    return 1;
}
