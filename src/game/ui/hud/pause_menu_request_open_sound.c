#include "common.h"
#include "names/game.h"

extern s8 D_0021F5EF;

/* Sets the byte flag D_0021F5EF. */
void pause_menu_request_open_sound(void) {
    D_0021F5EF = 1;
}
