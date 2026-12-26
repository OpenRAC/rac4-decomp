#include "common.h"
#include "names/levels.h"

extern void mp_game_setting_value_set(s32, s32, s32);
extern s32 mp_game_setting_read_from_list_entry(s32, s32);

// Run `mp_game_setting_value_set` for each of the 0x46 entries with the value
// `mp_game_setting_read_from_list_entry` returns for that entry and source.
void mp_game_settings_load_from_list_entry(s32 object, s32 source) {
    s32 i;
    for (i = 0; i < 0x46; i++) {
        mp_game_setting_value_set(object, i, mp_game_setting_read_from_list_entry(i, source));
    }
}
