#include "common.h"
#include "names/levels.h"

extern void mp_game_setting_pack(s32, s32, s32);

// Calls `mp_game_setting_pack` for each of the 0x46 entries with the index.
void mp_game_settings_pack_all(s32 arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < 0x46; i++) {
        mp_game_setting_pack(arg0, i, arg1);
    }
}
