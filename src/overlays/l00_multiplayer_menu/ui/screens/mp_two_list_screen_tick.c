#include "common.h"
#include "names/levels.h"

void mp_preview_models_draw();                              /* extern */
void mp_screen_tick();                              /* extern */

/* Runs the shared menu method `mp_screen_tick`, then `mp_preview_models_draw`. */
void mp_two_list_screen_tick(void) {
    mp_screen_tick();
    mp_preview_models_draw();
}
