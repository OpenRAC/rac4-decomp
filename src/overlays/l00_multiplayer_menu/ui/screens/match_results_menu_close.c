#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void music_play_random_in_range(s32, s32, s32);
extern void mp_screen_close_widgets(void *);
extern void mp_screen_release_resources(s32);
extern s8 mp_message_deferred_dispatch_enabled;

s8 mp_message_prompt_dispatch_enabled = 0;

// Clears the multiplayer menu state flags, refreshes the menu, and resets the menu buffer.
void match_results_menu_close(void *arg0) {
    mp_message_deferred_dispatch_enabled = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_screen_close_widgets(arg0);
    mp_screen_release_resources((s32)arg0);
    music_play_random_in_range(0, 0, 0x400);
}
