#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;

void level_get_challenge_set(s32);                               /* extern */

/* Calls `level_get_challenge_set` with the current level number. */
void level_get_challenge_set_current(void) {
    level_get_challenge_set(current_level);
}
