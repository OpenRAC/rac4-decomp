#include "common.h"
#include "names/levels.h"

void font_set_color_codes_level();                             /* extern */

/* Turns embedded text color codes off. */
void font_color_codes_off_level(void) {
    font_set_color_codes_level(0);
}
