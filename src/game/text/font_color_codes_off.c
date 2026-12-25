#include "common.h"
#include "names/game.h"

void font_set_color_codes();                                 /* extern */

/* Turns embedded text color codes off. */
void font_color_codes_off(void) {
    font_set_color_codes(0);
}
