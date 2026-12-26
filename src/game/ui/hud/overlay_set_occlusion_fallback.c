#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 overlay_occlusion_fallback_short_view[];
#define D_2396F4 (D_2396F4_[0])

/* Stores a value in the overlay state field that the overlay update copies to `occlusion_fallback_mode` every
   frame. */
void overlay_set_occlusion_fallback(s32 value) {
    overlay_occlusion_fallback = value;
}
