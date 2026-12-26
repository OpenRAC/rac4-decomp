#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Slot {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
} Slot;

typedef struct Inf {
    u8 pad0[0x24];
    s32 x24;
    s32 x28;
    u8 pad2C[5];
    u8 x31[0x27];
    u8 x58[1];
} Inf;

typedef struct Stats {
    s32 x0;
    u8 pad4[8];
    s32 xC;
    u8 pad10[2];
    u16 x12;
    u8 pad14[4];
    s32 x18;
    u8 pad1C[5];
    u8 x21;
    u8 x22;
    u8 x23;
    u8 x24;
    u8 x25;
    u8 pad26[0x10];
    s16 x36;
} Stats;

extern u8 level_progress[];
extern Stats player_progress;
extern s32 current_level;
// Initial value from level 01; the other levels sharing this code hold 0 at this address.
s32 current_mission = -1;

extern s32 challenge_id_get(s32 a, s32 b);
extern Inf *challenge_def_get(s32 a);
extern void reward_record_apply(u8 *p);
extern void reward_items_grant(u8 *p);
extern s32 mission_points_reward(s32 a, s32 b);
extern s32 challenge_bolt_reward(s32 a, s32 b);

// Updates the counters in `player_progress` for the current level and slot (`current_level`, `current_mission`).
void mission_award_totals(void) {
    Inf *p;
    s32 k;
    s32 n;

    p = challenge_def_get(challenge_id_get(current_level, current_mission));
    if (((Slot *)((current_level - 1) % 20 * 0x304 + current_mission * 12 + level_progress))->x9 == 0) {
        k = p->x24;
        if (k == 1) {
            player_progress.x21++;
        } else if (k == 2) {
            player_progress.x22++;
        } else if (k == 3) {
            player_progress.x23++;
        } else if (k == 4) {
            player_progress.x24++;
        } else if (k == 5) {
            player_progress.x25++;
        }
        if (player_progress.x36 < p->x28) {
            player_progress.x12 = p->x28;
            player_progress.x36 = p->x28;
            player_progress.x18 |= 1 << p->x28;
        }
        reward_record_apply(p->x31);
        reward_items_grant(p->x58);
    }
    n = mission_points_reward(current_level, current_mission);
    if (n != 0) {
        player_progress.xC += n;
    }
    n = challenge_bolt_reward(current_level, current_mission);
    if (n != 0) {
        player_progress.x0 += n;
    }
}

/* Check whether the current level and challenge slot allow the state change. */
s32 mission_exit_needs_transition(void)
{
    s32 level = current_level;

    if (level == 1 || level == 0x15) {
        s32 slot = current_mission;

        if (slot == 0xD || slot == 0x11 || slot == 0x15 || slot == 0x1C) {
            return 1;
        }
        return 0;
    }
    if (level == 0xF || level == 0x23) {
        return 0;
    }
    return 1;
}
