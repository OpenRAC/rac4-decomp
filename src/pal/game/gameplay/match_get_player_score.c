#include "common.h"
#include "pal/mask_state.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x418];
    s16 f418[20];
    s16 f440[20];
    u8 pad468[0x50];
    u8 f4B8[20];
    f32 f4CC[20];
    u8 pad51C[0x50];
    s16 f56C[10];
} Stats;

extern Stats match_stats;

/* Compute the indexed score for the active mode. */
s32 match_get_player_score(s32 index)
{
    s32 mode = D_L00_0021E070[0x1A9];
    s32 bonus;
    s32 difference;
    s32 points;

    if (mode != 0) {
        bonus = match_stats.f4B8[index] * 10;
        difference = match_stats.f418[index] - match_stats.f440[index];
        points = (s32)match_stats.f4CC[index];
        if (mode == 3) {
            difference = 0;
        }
        return (s32)((u32)difference + (u32)bonus + (u32)points);
    }
    return match_stats.f56C[index];
}
