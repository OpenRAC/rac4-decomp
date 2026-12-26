#include "common.h"
#include "names/game.h"

void sound_system_init();                                  /* extern */

/* Calls `sound_system_init` and returns 1. */
s32 func_00460158(void) {
    sound_system_init();
    return 1;
}
