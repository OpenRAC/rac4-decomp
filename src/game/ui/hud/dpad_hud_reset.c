#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { u8 pad[24]; s32 value[4][4]; u8 tail[12]; } Group;
extern Entry dpad_commands[];
extern Group dpad_hud_states[];
s32 dpad_hud_popup_timer = 0;
s32 dpad_hud_update_mask = 0;
/* Clears the four d-pad command entries and both players' panel tables, then marks only the
   icons for refresh. */
void dpad_hud_reset(void) {
    Entry *entry;
    s32 i, j;
    entry = dpad_commands;
    do {
        entry->a = 0;
        entry->b = 0;
        entry->c = 0;
        entry++;
    } while ((s32)entry < (s32)(dpad_commands + 4));
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            dpad_hud_states[i].value[0][j] = 0;
            dpad_hud_states[i].value[1][j] = 0;
            dpad_hud_states[i].value[2][j] = 0;
            dpad_hud_states[i].value[3][j] = 0;
        }
    }
    dpad_hud_popup_timer = 0;
    dpad_hud_update_mask = 2;
}
