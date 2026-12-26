#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void overlay_voice_done();                                  /* extern */

/* Forwards to overlay_voice_done. */
void overlay_voice_done_level(void) {
    overlay_voice_done();
}
