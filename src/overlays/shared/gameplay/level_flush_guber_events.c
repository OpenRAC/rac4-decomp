#include "common.h"
#include "names/levels.h"

void guber_events_flush();                              /* extern */

/* Calls `guber_events_flush`. */
void level_flush_guber_events(void) {
    guber_events_flush();
}
