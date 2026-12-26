#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void hud_icon_feed_push();                                  /* extern */

/* Forwards its arguments to `hud_icon_feed_push` and does nothing else. */
void hud_icon_feed_push_level(void) {
    hud_icon_feed_push();
}
