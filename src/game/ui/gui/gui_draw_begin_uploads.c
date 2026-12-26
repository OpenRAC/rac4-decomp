/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 texture_uploads_frame_begin(s32);

/* Starts the texture uploads of the frame with `texture_uploads_frame_begin`(0). */
void gui_draw_begin_uploads(void) {
    texture_uploads_frame_begin(0);
}
