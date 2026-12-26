/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 transition_scene_used_flags_end_short_view[];
#define D_221F2F (D_221F2F_[0])

/* Clears a 16-byte array. */
void transition_scene_clear_used(void) {
    s32 i;
    s8 *byte;

    i = 0xF;
    byte = &transition_scene_used_flags_end;
    do {
        *byte = 0;
        i -= 1;
        byte -= 1;
    } while (i >= 0);
}
