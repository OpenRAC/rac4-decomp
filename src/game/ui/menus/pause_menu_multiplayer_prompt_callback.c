/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 system_restart_in_multiplayer();
s32 ui_play_sound(s32);
s32 ui_player_set_mode(s32, s32);
s32 gui_context_current();

/* Prompt callback: with a nonzero argument it sets the player's UI mode to 0 and calls
   `system_restart_in_multiplayer`, otherwise it plays UI sound 12. */
void pause_menu_multiplayer_prompt_callback(void *confirmed) {
    if (confirmed != NULL) {
        ui_player_set_mode(gui_context_current(), 0);
        system_restart_in_multiplayer();
        return;
    }
    ui_play_sound(0xC);
}
