#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005DC638(void);
extern s32 func_L00_005E7398(s32, s32, s32);
extern s32 player_progress_short[];

// Advance the second word of `player_progress_short` through func_L00_005E7398 (mode 3).
void breakable_drop_bolts(s32 param) {
    player_progress_short[1] = func_L00_005E7398(param, func_L00_005DC638() + player_progress_short[1], 3);
}
