#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 hud_counter_player_records[];

/* Writes 2 to the first word of record `index` in `hud_counter_player_records` (0x50 bytes each). */
void hud_counter_screen_hide_level(s32 index) {
    *((s32 *)(hud_counter_player_records + (index * 0x50))) = 2;
}
