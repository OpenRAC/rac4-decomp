#include "common.h"
#include "names/game.h"

void overlay_voice_done();                                  /* extern */

/* Default overlay callback: calls `overlay_voice_done`. */
void overlay_default_callback(void) {
    overlay_voice_done();
}
