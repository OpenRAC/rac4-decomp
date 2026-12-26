#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 skill_point_flags_view[];

/* Returns how many of the 15 skill point bits of level are set. */
s32 skill_point_count(s32 level) {
    s32 i;
    s32 count;

    count = 0;
    i = 0;
    do {
        count += (skill_point_flags_view[(level - 1) % 20] >> i) & 1;
        i += 1;
    } while (i < 0xF);
    return count;
}
