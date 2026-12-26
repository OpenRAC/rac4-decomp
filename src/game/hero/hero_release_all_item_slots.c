#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 frame_counter_short;
void hero_release_item_slot(s32, s32, s32);

// Calls `hero_release_item_slot` six times with arg0, the index 0 to 5, and `frame_counter_short`.
void hero_release_all_item_slots(s32 arg0) {
    s32 i;

    i = 0;
    do {
        hero_release_item_slot(arg0, i, frame_counter_short);
        i += 1;
    } while (i < 6);
}
