#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 font_round_scale;

/* Sets the flag that makes text drawing and measuring round scales to tenths. */
void font_set_scale_rounding(s8 enabled) {
    font_round_scale = enabled;
}
