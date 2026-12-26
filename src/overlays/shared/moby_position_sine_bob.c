#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void position_update_sine_bob(s32);                               /* extern */

/* Calls `position_update_sine_bob` with the address 0x10 bytes into its argument. */
void moby_position_sine_bob(s32 arg0) {
    position_update_sine_bob(arg0 + 0x10);
}
