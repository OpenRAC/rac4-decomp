#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void texture_uploads_frame_begin();                                 /* extern */

/* Calls `texture_uploads_frame_begin` with 0. */
void texture_uploads_frame_begin_forward(void) {
    texture_uploads_frame_begin(0);
}
