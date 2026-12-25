#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 font_round_scale;

/* Returns the flag that makes text drawing and measuring round scales to tenths. */
u8 font_get_scale_rounding(void) {
    return font_round_scale;
}
