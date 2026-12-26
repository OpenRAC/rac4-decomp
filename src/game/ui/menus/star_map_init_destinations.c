#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 a; s32 b; s32 c; } DestinationEntry;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 star_map_arena_entries_short[];

/* Fills a table of 0xC-byte entries with defaults and bumps some entries. */
s32 star_map_init_destinations(void) {
    DestinationEntry *p;
    s32 i;
    s32 n;
    s32 count;

    count = 0xF;
    n = 0xB;
    star_map_arena_entries_short[34] = n;
    star_map_arena_entries_short[1] = 0;
    star_map_arena_entries_short[2] = 1;
    star_map_arena_entries_short[4] = 2;
    star_map_arena_entries_short[5] = 0;
    star_map_arena_entries_short[7] = 4;
    star_map_arena_entries_short[8] = 0;
    star_map_arena_entries_short[10] = 5;
    star_map_arena_entries_short[11] = 0;
    star_map_arena_entries_short[13] = 1;
    star_map_arena_entries_short[14] = 1;
    star_map_arena_entries_short[16] = 6;
    star_map_arena_entries_short[17] = 0;
    star_map_arena_entries_short[19] = 8;
    star_map_arena_entries_short[20] = 0;
    star_map_arena_entries_short[22] = 2;
    star_map_arena_entries_short[23] = 1;
    star_map_arena_entries_short[25] = 7;
    star_map_arena_entries_short[26] = 0;
    star_map_arena_entries_short[28] = 0xA;
    star_map_arena_entries_short[29] = 0;
    star_map_arena_entries_short[31] = 3;
    star_map_arena_entries_short[32] = 1;
    star_map_arena_entries_short[35] = 0;
    star_map_arena_entries_short[37] = 0xD;
    star_map_arena_entries_short[38] = 0;
    star_map_arena_entries_short[40] = 4;
    star_map_arena_entries_short[41] = 1;
    n = 0xE;
    star_map_arena_entries_short[43] = n;
    star_map_arena_entries_short[44] = 0;
    star_map_arena_entries_short[46] = count;
    star_map_arena_entries_short[47] = 0;
    if (is_online_game == 0) {
        if (D_0021EDD8 == 1) {
            p = (DestinationEntry *)(star_map_arena_entries_short + 1);
            for (i = count; i >= 0; i--) {
                if (p->b == 0) {
                    p->a += 0x14;
                }
                p++;
            }
        }
    }
    return count;
}
