#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 view_contains_point(s32, s32, void *);
extern s32 level_cuboids_short;

/* Return the entry at index `index` of the table (offset 0x80 per entry) passed through `view_contains_point`, or 0 when index is -1. */
s32 cuboid_contains_point(s32 a, s32 index, void *result) {
    if (index == -1) {
        return 0;
    }
    return view_contains_point(level_cuboids_short + (index << 7), a, result);
}
