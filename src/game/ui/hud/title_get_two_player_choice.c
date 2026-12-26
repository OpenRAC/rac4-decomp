#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 title_two_player_choice;

/* Returns the choice of one or two players that the title menu stored. */
s32 title_get_two_player_choice(void) {
    return title_two_player_choice;
}
