#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; f32 repair_heal_factor; u8 pad2[0x10]; } DifficultyRow;
extern DifficultyRow difficulty_scaling_table[];
extern s32 game_difficulty;
extern void *local_hero_get(s32);

/* Returns the health a drone gives the player: max health times the difficulty row's factor, at
   least 1. */
s32 repair_drone_hero_heal_amount(void *moby) {
    s32 amount;
    void *hero = local_hero_get(**(s16 **)(moby + 0xAC));
    amount = *(f32 *)(hero + 0x2F24) * difficulty_scaling_table[game_difficulty].repair_heal_factor;
    if (amount <= 0) amount = 1;
    return amount;
}
