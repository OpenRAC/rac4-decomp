#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_overlays_request();                                  /* extern */

/* Sets or clears bits of a context's requested overlays through `ui_overlays_request`. */
void ui_overlays_request_level(void) {
    ui_overlays_request();
}
