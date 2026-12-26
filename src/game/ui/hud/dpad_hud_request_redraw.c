#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 dpad_hud_states_short[];

/* Set bit 0 of the words at offsets 0x10 and 0x74 of the block `dpad_hud_states_short`. */
void dpad_hud_request_redraw(void) {
    s32 *p = (s32 *)dpad_hud_states_short;
    s32 a = p[4];
    s32 b = p[29];
    p[4] = a | 1;
    p[29] = b | 1;
}
