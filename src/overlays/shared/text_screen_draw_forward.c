#include "common.h"
#include "names/levels.h"

void text_screen_draw();                              /* extern */

/* Draws the paged text screen. */
void text_screen_draw_forward(void) {
    text_screen_draw();
}
