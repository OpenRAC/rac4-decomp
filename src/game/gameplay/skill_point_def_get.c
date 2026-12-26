#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 skill_point_defs[];

/* Returns the address of record arg0 (0x30 bytes each) in the `skill_point_defs` table. */
void *skill_point_def_get(s32 arg0) {
    return (arg0 * 0x30) + skill_point_defs;
}
