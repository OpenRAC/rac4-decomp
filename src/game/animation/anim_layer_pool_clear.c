#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 anim_layer_used_flags_short[];

/* Clear the 0x20 bytes at `anim_layer_used_flags_short`, from the last one down to the first. */
void anim_layer_pool_clear(void) {
    s32 i = 0x1F;
    s8 *p = anim_layer_used_flags_short;
    p += 0x1F;
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
