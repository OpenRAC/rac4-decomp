#include "common.h"
#include "names/levels.h"

void mp_screen_close_widgets();                              /* extern */
void mp_screen_pop_layer(s32);                           /* extern */
void mp_screen_close_frame(s32);                           /* extern */

/* Runs three shared menu steps on the screen: `mp_screen_close_widgets`, `mp_screen_close_frame` and
   `mp_screen_pop_layer`. */
void mp_four_toggle_screen_close(s32 menu) {
    mp_screen_close_widgets();
    mp_screen_close_frame(menu);
    mp_screen_pop_layer(menu);
}
