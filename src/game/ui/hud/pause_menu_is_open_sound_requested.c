#include "common.h"
#include "names/game.h"

extern u8 D_0021F5EF;

/* Returns the byte flag D_0021F5EF. */
u8 pause_menu_is_open_sound_requested(void) {
    return D_0021F5EF;
}
