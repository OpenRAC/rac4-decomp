#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_message_deferred_dispatch_enabled;

void mp_unread_message_icon_set();                             /* extern */
void mp_unread_message_label_set();                             /* extern */
void mp_screen_close_widgets(s32);                           /* extern */
void mp_screen_release_resources(s32);                           /* extern */
extern s8 mp_message_prompt_dispatch_enabled;

/* Closes the main online menu: clears two menu flags, detaches the two objects set through
   `mp_unread_message_icon_set` and `mp_unread_message_label_set`, and runs the common page shutdown. */
void mp_main_menu_close(s32 screen) {
    mp_message_deferred_dispatch_enabled = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_unread_message_icon_set(0);
    mp_unread_message_label_set(0);
    mp_screen_close_widgets(screen);
    mp_screen_release_resources(screen);
}
