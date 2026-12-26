#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void popup_queue_init();                                  /* extern */

/* Forwards to `popup_queue_init`. */
void popup_queue_init_forward(void) {
    popup_queue_init();
}
