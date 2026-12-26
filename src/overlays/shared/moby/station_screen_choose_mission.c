#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct ChallengeDef {
    u8 pad[0x14];
    s32 f14;
} ChallengeDef;

extern ChallengeDef *func_006C1008(s32);
extern s32 func_L00_00702608(s32, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

extern s32 current_level;
extern u8 *D_0021EBD0;
extern u8 D_0021EBF0;
typedef struct MissionProgress {
    u8 pad[9];
    u8 f9;
    u8 pad2[2];
} MissionProgress;

extern u8 level_progress[];

u8 D_00220B61 = 0;

static inline MissionProgress *func_L01_003CC2F8_entry(s32 i) {
    return (MissionProgress *)(i * 0xC + ((current_level - 1) % 20) * 0x304 + level_progress);
}

/* Sets the flag D_00220B61: clear if entry `index` is 9 or higher and is already finished or has
   a set byte in the level record, else set. Then, unless D_0021EBF0 is set, puts the D_0021EBD0
   moby in state 0x10. */
void station_screen_choose_mission(s32 index) {
    ChallengeDef *entry;

    entry = func_006C1008(func_L00_00702608(current_level, index));
    if (index >= 9 && (entry->f14 != 0 ||
        func_L01_003CC2F8_entry(index)->f9 != 0)) {
        D_00220B61 = 0;
    } else {
        D_00220B61 = 1;
    }
    if (D_0021EBF0 == 0) {
        moby_set_state_level(D_0021EBD0, 0x10, -1);
    }
}
