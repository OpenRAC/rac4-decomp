/* cflags: @ee29 -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s16 func_L00_005C9580(void);
extern s32 mp_profile_card_next_step;

/* Sets `mp_profile_card_next_step` to 6 when func_L00_005C9580 returns 2 and to 7 otherwise, and returns the
   value written. */
s32 mp_profile_card_choose_followup_step(void) {
    s32 result;
    if (func_L00_005C9580() == 2) {
        mp_profile_card_next_step = result = 6;
    } else {
        mp_profile_card_next_step = result = 7;
    }
    return result;
}
