#include "common.h"
#include "names/levels.h"

void font_set_color_codes_level();                             /* extern */

/* Turns embedded text color codes on. */
void font_color_codes_on_level(void) {
    font_set_color_codes_level(1);
}
