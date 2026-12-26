#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void font_upload_textures();                                  /* extern */

/* Forwards to `font_upload_textures`. */
void font_upload_textures_forward(void) {
    font_upload_textures();
}
