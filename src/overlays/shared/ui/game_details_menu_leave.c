#include "common.h"
#include "names/levels.h"

void mp_screen_close_widgets();                              /* extern */
void mp_screen_release_resources(s32);                           /* extern */

/* Leaves a menu page: runs the shared step `mp_screen_close_widgets`, then the page cleanup
   `mp_screen_release_resources`. */
void game_details_menu_leave(s32 page) {
    mp_screen_close_widgets();
    mp_screen_release_resources(page);
}
