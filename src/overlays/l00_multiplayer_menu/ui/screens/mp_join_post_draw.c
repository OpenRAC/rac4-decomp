#include "common.h"
#include "names/levels.h"

void mp_preview_models_draw();                              /* extern */
void mp_screen_tick();                              /* extern */

/* Runs the base menu post-draw and then the join screen's own draw step. */
void mp_join_post_draw(void) {
    mp_screen_tick();
    mp_preview_models_draw();
}
