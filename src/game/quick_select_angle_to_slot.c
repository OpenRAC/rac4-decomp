#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 angle_to_sector(f32, s32);
extern u8 quick_select_angle_sector_slots[];

/* Return the byte of table `quick_select_angle_sector_slots` at the index `angle_to_sector` gives for 0x20. */
u8 quick_select_angle_to_slot(f32 angle) {
    return *(angle_to_sector(angle, 0x20) + quick_select_angle_sector_slots);
}
