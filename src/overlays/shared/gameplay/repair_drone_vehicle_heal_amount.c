#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; f32 repair_heal_factor; u8 pad2[0x10]; } DifficultyRow;
extern DifficultyRow difficulty_scaling_table[];
extern s32 game_difficulty;
extern void *vehicle_get(s32);

/* Returns the health a drone gives its vehicle: half of max health times the difficulty row's
   factor, at least 1. */
s32 repair_drone_vehicle_heal_amount(void *moby) {
    s32 amount;
    void *vehicle = vehicle_get(*(s16 *)(*(u8 **)(moby + 0xAC) + 2));
    amount = *(f32 *)(vehicle + 0x2EC) * difficulty_scaling_table[game_difficulty].repair_heal_factor * 0.5f;
    if (amount <= 0) amount = 1;
    return amount;
}
