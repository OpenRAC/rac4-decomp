#include "common.h"
#include "names/levels.h"

extern void mp_game_setting_value_set(s32, s32, s32);
extern s32 func_L00_0070C620(s32, s32);

// Run `mp_game_setting_value_set` for each of the 0x46 entries with the value
// func_L00_0070C620 returns for that entry and source.
void func_L00_0070C928(s32 object, s32 source) {
    s32 i;
    for (i = 0; i < 0x46; i++) {
        mp_game_setting_value_set(object, i, func_L00_0070C620(i, source));
    }
}
