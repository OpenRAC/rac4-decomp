#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 title_two_player_choice;

/* Stores a flag word that `title_get_two_player_choice` returns. */
void title_set_two_player_choice(s32 value) {
    title_two_player_choice = value;
}
