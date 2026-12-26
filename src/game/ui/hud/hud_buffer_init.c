#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 hud_buffer_base_address[];
extern s32 hud_texture_tables_short[];

/* Loads value from `hud_buffer_base_address` and stores it plus 0x4B000 to `hud_texture_tables_short` fields. */
void hud_buffer_init(void) {
    s32 val = hud_buffer_base_address[0];
    hud_texture_tables_short[1] = val;
    hud_texture_tables_short[2] = val + 0x4B000;
}
