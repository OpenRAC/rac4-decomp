#include "common.h"
#include "names/game.h"

extern s8 D_0021F5EF;

/* Clears the byte flag D_0021F5EF. */
void pause_menu_clear_open_sound_request(void) {
    D_0021F5EF = 0;
}
