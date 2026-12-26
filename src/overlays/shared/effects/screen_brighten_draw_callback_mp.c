#include "common.h"
#include "names/levels.h"

void screen_brighten_draw_mp();                              /* extern */

/* Calls `screen_brighten_draw_mp`. */
void screen_brighten_draw_callback_mp(void) {
    screen_brighten_draw_mp();
}
