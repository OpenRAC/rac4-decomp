#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 current_level;

void level_challenge_count(s32);                               /* extern */

/* Passes the current level number to `level_challenge_count`. */
void func_L00_00693610(void) {
    level_challenge_count(current_level);
}
