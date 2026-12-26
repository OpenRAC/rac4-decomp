#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 frame_counter;

extern s32 font_texture_refresh_frame;

/* Sets `font_texture_refresh_frame` to one less than `frame_counter`. */
void font_request_texture_refresh(void) {
    font_texture_refresh_frame = frame_counter - 1;
}
