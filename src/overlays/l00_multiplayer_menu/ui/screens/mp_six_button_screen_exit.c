#include "common.h"
#include "names/levels.h"

void mp_screen_close_widgets();                              /* extern */
void mp_screen_pop_layer(s32);                           /* extern */
void mp_screen_close_frame(s32);                           /* extern */

/* Leaves a screen: closes its widgets, releases its frame slot and pops its layout. */
void mp_six_button_screen_exit(s32 screen) {
    mp_screen_close_widgets();
    mp_screen_close_frame(screen);
    mp_screen_pop_layer(screen);
}
