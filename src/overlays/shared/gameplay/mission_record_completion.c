#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 game_difficulty;
s32 current_mission = 0;
extern u8 level_progress_short[];
extern void func_L00_005DC988(void);
extern void mission_award_totals(void);
extern void func_L00_005DB7C0(void);
extern void func_L00_005DA5D8(s32, s32);

/* Records a mission win: counts it (up to 255) and keeps the highest difficulty plus one it was
   beaten on, then saves. */
void mission_record_completion(void) {
    u8 *progress;
    s32 difficulty_rank;

    func_L00_005DC988();
    mission_award_totals();
    progress = &level_progress_short[current_mission * 0xC + ((current_level - 1) % 20) * 0x304];
    if (progress[9] < 0xFF) {
        progress[9] = progress[9] + 1;
    }
    progress = &level_progress_short[current_mission * 0xC + ((current_level - 1) % 20) * 0x304];
    difficulty_rank = game_difficulty + 1;
    if (progress[0xA] < difficulty_rank) {
        progress[0xA] = difficulty_rank;
    }
    func_L00_005DB7C0();
    func_L00_005DA5D8(0, -1);
}
