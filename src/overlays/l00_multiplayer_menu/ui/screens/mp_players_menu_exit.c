#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_message_deferred_dispatch_enabled;

void mp_unread_message_icon_set();                             /* extern */
void mp_unread_message_label_set();                             /* extern */
void mp_screen_close_widgets(s32);                           /* extern */
void mp_screen_release_resources(s32);                           /* extern */
extern s8 mp_message_prompt_dispatch_enabled;

/* Leaves the players page: clears two menu flags, calls `mp_unread_message_icon_set` and `mp_unread_message_label_set`
   with 0, and runs the base page cleanup. */
void mp_players_menu_exit(s32 page) {
    mp_message_deferred_dispatch_enabled = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_unread_message_icon_set(0);
    mp_unread_message_label_set(0);
    mp_screen_close_widgets(page);
    mp_screen_release_resources(page);
}
