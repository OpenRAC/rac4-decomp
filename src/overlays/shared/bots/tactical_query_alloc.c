#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { s32 t; u16 a; u16 b; u16 c; u16 d; u16 e; } TacticalQuery;
extern s32 game_frame_count;
extern TacticalQuery tactical_queries[];
/* Picks a free query record (expired, with no steps, or untagged) among slots 1 to 7, resets its
   progress and returns it through `out`. Leaves `out` alone when all are busy. */
s32 tactical_query_alloc(TacticalQuery **out)
{
    s32 i;
    TacticalQuery *query;
    if (out == 0) return 1;
    for (i = 1; i < 8; i++) {
        query = &tactical_queries[i];
        if (query->t < game_frame_count || query->b == 0 || query->e == 0xFFFF) {
            *out = query; query->a = 0; (*out)->d = 0; return 1;
        }
    }
    return 1;
}
