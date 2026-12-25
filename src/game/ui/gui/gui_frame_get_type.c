#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_frame_type;

/* Returns the frame element type id. */
s32 gui_frame_get_type(void) {
    return gui_frame_type;
}
