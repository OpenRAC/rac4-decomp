#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Stats {
    s32 x0;
    s32 x4;
    s32 x8;
} Stats;

typedef struct Rec {
    u8 pad0[0x20];
    s32 x20;
    s32 bolt_reward;
    u8 item_ids[1];
} Rec;

extern Stats player_progress;
extern Rec *level_challenge_def_get(s32 record);
extern void reward_record_apply(u8 *p);

/* Grants a reward record: its items, its amount rounded down to hundreds and its second amount
   added to the saved totals. */
void reward_grant(s32 reward_id) {
    Rec *reward = level_challenge_def_get(reward_id);
    reward_record_apply(reward->item_ids);
    if (reward->bolt_reward != 0) {
        player_progress.x0 += (s32)(reward->bolt_reward * 0.01f) * 100;
    }
    if (reward->x20 != 0) {
        player_progress.x8 += reward->x20;
    }
}
