#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_players[];

// Access array, load pointer from struct, optionally zero a field
void hero_moby_collision_suspend(s32 arg0) {
    s32 *base = (s32 *)mp_players;
    s32 *entry = base + arg0 * (0x470 / 4);
    void *ptr = (void *)entry[0x124 / 4];
    if (ptr != NULL) {
        *(s32 *)((u32)ptr + 0x98) = 0;
    }
}
