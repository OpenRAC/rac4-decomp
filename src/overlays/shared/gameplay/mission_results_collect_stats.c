#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern s32 func_L00_005DC7F8(s32, s32);
extern s32 func_L00_005DC880(s32, s32);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L00_00693348(void *, s32, s32, s32);
extern s32 current_level;
extern s32 current_mission;
extern u8 hero_stats_short[];

typedef struct MissionStats {
    u8 pad0[0x14];
    s32 bolt_reward;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 f28[0x4C];
} MissionStats;

extern MissionStats mission_accuracy_stats_short;

// Sets up the record at `mission_accuracy_stats_short`: a callback pass, then timing fields from the frame count.
void mission_results_collect_stats(void) {
    MissionStats *rec;
    void (**cb)(void *, void *);

    func_L00_005BCAE0(&mission_accuracy_stats_short, 0, 0x74);
    cb = func_L00_005DEBD0(0x2682, 0, 0x28);
    if (cb != 0 && *cb != 0) {
        (*cb)(hero_stats_short, hero_stats_short + 0x2A0);
    }
    rec = &mission_accuracy_stats_short;
    rec->f20 = (current_level % 20 == 0xF) ? 0xA : 0xF;
    rec->f18 = func_L00_005DC7F8(current_level, current_mission);
    rec->bolt_reward = func_L00_005DC880(current_level, current_mission);
    rec->f24 = func_L00_00693348(rec->f28, -1, -1, 0);
}
