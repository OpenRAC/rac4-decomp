#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_players[];

// Reload the +0x98 field of the indexed entry's linked object from its source.
void hero_moby_collision_restore(s32 index) {
    u8 *record = mp_players + index * 0x470;
    u8 *ptr = *(u8 **)(record + 0x124);
    if (ptr != 0) {
        u8 *source = *(u8 **)(ptr + 0x24);
        *(s32 *)(ptr + 0x98) = *(s32 *)(source + 0x10);
    }
}
