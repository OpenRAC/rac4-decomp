/* Increment the 32-bit global by 0x100 and return its new value. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_next_id_base;

/* Adds 0x100 to the id base counter and returns the new value. */
s32 gui_id_base_next(void) {
    s32 temp_v1;

    temp_v1 = gui_next_id_base + 0x100;
    gui_next_id_base = temp_v1;
    return temp_v1;
}
