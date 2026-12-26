#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *local_hero_get(s32);
typedef struct {
    u8 pad[0x5F0];
    u8 captured_count[10];
} MatchStats;
extern MatchStats match_stats_short[];

// Returns byte f5F0[idx] of `match_stats_short` for idx = the word at 0x2F14 of `local_hero_get`'s object, or 0 when null or idx >= 10.
u8 match_get_team_lives_left(s32 player) {
    u8 value;
    void *hero;
    u32 index;

    value = 0;
    hero = local_hero_get(player);
    if (hero == 0) {
        return 0;
    }
    index = *(u32 *)((u8 *)hero + 0x2F14);
    if (index < 0xA) {
        value = match_stats_short[0].captured_count[index];
    }
    return value;
}
