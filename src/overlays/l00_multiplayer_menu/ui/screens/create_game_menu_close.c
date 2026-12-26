#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_message_prompt_dispatch_enabled;

void mp_unread_message_icon_set();                             /* extern */
void mp_unread_message_label_set();                             /* extern */
void mp_screen_close_widgets(s32);                           /* extern */
void mp_screen_release_resources(s32);                           /* extern */
extern s8 mp_message_deferred_dispatch_enabled;

/* Runs when the create game screen closes: clears the two text focus widgets and flags, then
   does the base screen's closing steps. */
void create_game_menu_close(s32 menu) {
    mp_unread_message_label_set(0);
    mp_unread_message_icon_set(0);
    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 0;
    mp_screen_close_widgets(menu);
    mp_screen_release_resources(menu);
}
