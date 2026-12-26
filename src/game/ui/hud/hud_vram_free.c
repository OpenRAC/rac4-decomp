#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

u32 hud_vram_used_end = 0;

/* Returns 0 or (0x1D0000 - `hud_vram_used_end`) >> 2. */
u32 hud_vram_free(void) {
    u32 var_a0;

    var_a0 = 0;
    if (hud_vram_used_end <= 0x1CFFFF) {
        var_a0 = (0x1D0000 - hud_vram_used_end) >> 2;
    }
    return var_a0;
}
