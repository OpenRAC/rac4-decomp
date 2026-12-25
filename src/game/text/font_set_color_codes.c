#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 font_color_codes_enabled;

/* Sets the flag that makes the string drawer obey the color codes embedded in text. */
void font_set_color_codes(s8 enabled) {
    font_color_codes_enabled = enabled;
}
