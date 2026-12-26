#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 hud_health_player_records[];

/* Writes 2 to the word at +0x40 of record `index` in `hud_health_player_records` (0x50 bytes each). */
void hud_health_screen_hide_level(s32 index) {
    u8 *ptr;
    ptr = hud_health_player_records + (index * 0x50);
    *(s32 *)(ptr + 0x40) = 2;
}
