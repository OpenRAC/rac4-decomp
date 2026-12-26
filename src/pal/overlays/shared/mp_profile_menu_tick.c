#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void sound_system_init(void);

// Runs `sound_system_init` and returns 1.
s32 mp_profile_menu_tick(void) {
    sound_system_init();
    return 1;
}
