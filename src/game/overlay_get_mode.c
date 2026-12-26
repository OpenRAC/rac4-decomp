#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 overlay_current_mode;

/* Returns the word at `overlay_current_mode`. */
s32 overlay_get_mode(void) {
    return overlay_current_mode;
}
