#include "common.h"
#include "names/game.h"

/* Returns 0. The weapon event queue calls it as a test that can hold an event back, so it never
   does. */
s32 weapon_event_should_hold(void) {
    return 0;
}
