#include "common.h"
#include "names/levels.h"

void mp_preview_models_draw();                              /* extern */
void mp_screen_tick();                              /* extern */

/* Draws the profile editor: the common menu drawing, then the preview models. */
void mp_profile_editor_draw(void) {
    mp_screen_tick();
    mp_preview_models_draw();
}
