#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 ui_overlay_slots_short[];

// Set the +4 word of each of the `hero_count_ptr` entries of `ui_overlay_slots_short` (16 bytes each)
// to 0x133 when `is_online_game` is 1, to 0x3F when `is_online_game` is 0 and D_0021EDD8 is
// 1, and to 0x37 otherwise.
void ui_overlays_set_default_masks(void) {
    s32 value;
    s32 i;
    if (is_online_game == 1) {
        value = 0x133;
    } else if (is_online_game != 0) {
        value = 0x37;
    } else if ((D_0021EDD8 ^ 1) == 0) {
        value = 0x3F;
    } else {
        value = 0x37;
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        ui_overlay_slots_short[1 + i * 4] = value;
    }
}
