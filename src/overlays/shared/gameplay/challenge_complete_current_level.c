#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_level;

void challenge_complete(s32, s32);                      /* extern */

/* Completes the challenge with the given index on the current level. */
void challenge_complete_current_level(s32 index) {
    challenge_complete(current_level, index);
}
