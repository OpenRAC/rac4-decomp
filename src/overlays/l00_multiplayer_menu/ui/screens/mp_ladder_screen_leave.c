#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_message_deferred_dispatch_enabled;

void mp_unread_message_icon_set();                             /* extern */
void mp_unread_message_label_set();                             /* extern */
void mp_screen_close_widgets(s32);                           /* extern */
void mp_screen_release_resources(s32);                           /* extern */
extern s8 mp_message_prompt_dispatch_enabled;

/* Clears the bytes `mp_message_deferred_dispatch_enabled` and `mp_message_prompt_dispatch_enabled`, calls two functions with 0, then runs the two
   shared menu steps with the menu; probably the screen's leave handler. */
void mp_ladder_screen_leave(s32 menu) {
    mp_message_deferred_dispatch_enabled = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_unread_message_icon_set(0);
    mp_unread_message_label_set(0);
    mp_screen_close_widgets(menu);
    mp_screen_release_resources(menu);
}
