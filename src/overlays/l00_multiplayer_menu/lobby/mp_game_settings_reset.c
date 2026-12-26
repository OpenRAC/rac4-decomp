#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 pad12[8];
} GroupOverride;

extern void mp_game_setting_value_set(s32 *a0, s32 a1, s32 a2);
extern GroupOverride mp_game_setting_overrides[];

/* Clears the 0x46 slots, then resets entries 1..15 of the table. */
void mp_game_settings_reset(s32 *a0) {
    s32 i;

    for (i = 0; i < 0x46; i++) {
        mp_game_setting_value_set(a0, i, 0);
    }
    for (i = 1; i < 16; i++) {
        mp_game_setting_overrides[i].f0 = 0;
        mp_game_setting_overrides[i].f8 = 0;
    }
}
