#include "common.h"
#include "names/levels.h"

void mp_screen_close_widgets();                              /* extern */
void mp_screen_pop_layer(s32);                           /* extern */

/* Runs `mp_screen_close_widgets` and then `mp_screen_pop_layer`, which pops the menu stack by one. */
void mp_game_info_menu_leave(s32 page) {
    mp_screen_close_widgets();
    mp_screen_pop_layer(page);
}
