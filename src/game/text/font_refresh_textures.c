#include "common.h"
#include "names/game.h"

void font_upload_textures();                                  /* extern */

/* Calls `font_upload_textures`, which the string drawer also runs before building its packets. */
void font_refresh_textures(void) {
    font_upload_textures();
}
