#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;

void skill_point_count(s32);                               /* extern */

/* Passes the current level number to `skill_point_count`. */
void skill_point_count_current(void) {
    skill_point_count(current_level);
}
