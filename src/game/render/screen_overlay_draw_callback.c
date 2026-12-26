#include "common.h"
#include "names/game.h"

void screen_overlay_draw();                                  /* extern */

/* Draw callback that calls `screen_overlay_draw`. */
void screen_overlay_draw_callback(void) {
    screen_overlay_draw();
}
