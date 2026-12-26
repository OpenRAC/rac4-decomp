#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern u8 D_003093C8[0xD0];
extern u32 team_upgrade_open_player_mask;

/* Clears the 0xD0-byte buffer at 0x3093C8 and zeroes the flag word `team_upgrade_open_player_mask`. */
void team_upgrade_clear_all(void) {
    fill_words(D_003093C8, 0, 0xD0);
    fill_words(&team_upgrade_open_player_mask, 0, 4);
}
