/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 mp_screen_push_layer();
s32 mp_screen_open_frame(s32, s32, s32);
s32 mp_screen_add_widget_user(s32, s32);

/* Sets up a screen's frame: pushes its layout, opens the frame with title `title` and help text
   `hint`, and counts one more user of it. */
void mp_screen_setup_frame(s32 screen, s32 title, s32 hint) {
    mp_screen_push_layer();
    mp_screen_open_frame(screen, title, hint);
    mp_screen_add_widget_user(screen, title);
}
