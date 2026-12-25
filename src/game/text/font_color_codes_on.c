#include "common.h"
#include "names/game.h"

void font_set_color_codes();                                 /* extern */

/* Turns embedded text color codes on. */
void font_color_codes_on(void) {
    font_set_color_codes(1);
}
