#include "common.h"
#include "names/levels.h"

void mp_screen_pop_layer(s32);                           /* extern */
void mp_screen_close_frame(s32);                           /* extern */
void mp_screen_remove_widget_user();                              /* extern */

/* Releases a menu page's shared resources by running its three cleanup steps in turn. */
void mp_screen_release_resources(s32 page) {
    mp_screen_remove_widget_user();
    mp_screen_close_frame(page);
    mp_screen_pop_layer(page);
}
