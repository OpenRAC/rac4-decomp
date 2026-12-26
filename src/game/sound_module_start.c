#include "common.h"
#include "names/game.h"

void sound_system_init();                                  /* extern */

/* Calls `sound_system_init` and returns 1. */
s32 sound_module_start(void) {
    sound_system_init();
    return 1;
}
