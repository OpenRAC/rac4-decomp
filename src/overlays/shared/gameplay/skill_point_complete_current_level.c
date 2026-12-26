#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;

void skill_point_complete(s32, s32);                      /* extern */

/* Completes the skill point with the given index on the current level. */
void skill_point_complete_current_level(s32 index) {
    skill_point_complete(current_level, index);
}
