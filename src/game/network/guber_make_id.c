#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 guber_slot_counters[];

/* Increments the use counter of a category's slot and returns an id packed from category,
   player, slot and the old counter. */
s32 guber_make_id(s32 category, s32 player, s32 slot) {
    u16 *temp_a3;
    u16 temp_v1;

    temp_a3 = (u16 *)((slot * 2) + (category * 0x600) + guber_slot_counters);
    temp_v1 = *temp_a3;
    *temp_a3 = temp_v1 + 1;
    return (category << 0x18) | (player << 0x1C) | (slot & 0xFFF) | (((s32)(temp_v1 << 0x10) >> 4) & 0xFFF000);
}
