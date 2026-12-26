/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s32 func_00633A10(s32);

extern s32 first_hero;
extern s32 is_multiplayer[];
extern u8 *local_play_mode;

// Pick the two slots of the linked state (swapped when the first is already slot 0) and cache their entries.
void control_boss_cache_players(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    if (is_multiplayer[0] == 0 && (s32)local_play_mode == 1) {
        if (*(s32 *)(vars + 0x280) == func_00633A10(0)) {
            *(s32 *)(vars + 0x280) = func_00633A10(1);
            *(s32 *)(vars + 0x284) = func_00633A10(0);
        } else {
            *(s32 *)(vars + 0x280) = func_00633A10(0);
            *(s32 *)(vars + 0x284) = func_00633A10(1);
        }
        *(s32 *)(vars + 0x1C4) = *(s32 *)(*(s32 *)(vars + 0x280) + 0x2EF0);
        *(s32 *)(vars + 0x1C8) = *(s32 *)(*(s32 *)(vars + 0x284) + 0x2EF0);
    } else {
        *(s32 *)(vars + 0x280) = func_00633A10(0);
        *(s32 *)(vars + 0x284) = 0;
        *(s32 *)(vars + 0x1C4) = *(s32 *)(first_hero + 0x2EF0);
        *(s32 *)(vars + 0x1C8) = 0;
    }
}
