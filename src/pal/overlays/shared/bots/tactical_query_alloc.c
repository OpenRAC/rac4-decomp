#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern u8 tactical_queries[];

/* Picks a free query record (expired, with no steps, or untagged) among slots 1 to 7, resets its
   progress and returns it through `out`. Leaves `out` alone when all are busy. */
s32 tactical_query_alloc(void **out)
{
    s32 threshold;
    s32 index;
    u8 *row;

    if (out == NULL) {
        return 1;
    }
    threshold = game_frame_count;
    for (index = 1; index < 8; index++) {
        row = tactical_queries + index * 0x10;
        if (*(s32 *)(row + 0) < threshold ||
            *(u16 *)(row + 6) == 0 ||
            *(u16 *)(row + 0xC) == 0xFFFF) {
            *out = row;
            *(s16 *)(row + 4) = 0;
            *(s16 *)((u8 *)*out + 0xA) = 0;
            return 1;
        }
    }
    return 1;
}
