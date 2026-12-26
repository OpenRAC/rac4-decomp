#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_00702608(s32, s32);
extern void *func_006C1008(s32);
extern s32 func_L00_005DC7F8(s32, s32);
extern s32 func_L00_005DC880(s32, s32);
extern void reward_record_apply(u8 *arg0);
extern void reward_items_grant(u8 *p);

typedef struct {
    s32 bolts;
    u8 pad4[8];
    s32 fC;
    u8 pad10[2];
    u16 selected_extra;
    u8 pad14[4];
    s32 unlocked_extras;
    u8 pad1C[5];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[0x10];
    s16 f36;
} PlayerProgress;

extern PlayerProgress player_progress_short;
extern u8 level_progress_short[];
extern s32 current_level;
s32 current_mission = 0;

// Bumps the counter for the entry's kind, updates the bit mask and the time word, then folds two counters into the table.
void mission_award_totals(void) {
    u8 *s;
    s32 v;
    s32 n;

    s = (u8 *)func_006C1008(func_L00_00702608(current_level, current_mission));
    if (level_progress_short[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 9] == 0) {
        v = *(s32 *)(s + 0x24);
        if (v == 1) {
            player_progress_short.f21++;
        } else if (v == 2) {
            player_progress_short.f22++;
        } else if (v == 3) {
            player_progress_short.f23++;
        } else if (v == 4) {
            player_progress_short.f24++;
        } else if (v == 5) {
            player_progress_short.f25++;
        }
        if (player_progress_short.f36 < *(s32 *)(s + 0x28)) {
            player_progress_short.selected_extra = *(s32 *)(s + 0x28);
            player_progress_short.f36 = (u16)*(s32 *)(s + 0x28);
            player_progress_short.unlocked_extras |= 1 << *(s32 *)(s + 0x28);
        }
        reward_record_apply(s + 0x31);
        reward_items_grant(s + 0x58);
    }
    n = func_L00_005DC7F8(current_level, current_mission);
    if (n != 0) {
        player_progress_short.fC += n;
    }
    n = func_L00_005DC880(current_level, current_mission);
    if (n != 0) {
        player_progress_short.bolts += n;
    }
}
