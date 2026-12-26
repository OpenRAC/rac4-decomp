/* Call the catalogued PAL overlay helper at 0x70BF98, write 3 into the gp-relative global, and return 1. */
/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_menu_install_wait_callbacks();
extern s32 mp_profile_card_next_step;

/* Calls `mp_menu_install_wait_callbacks`, sets `mp_profile_card_next_step` to 3 and returns 1. */
s32 mp_profiles_resume_menu_frame(void) {
    mp_menu_install_wait_callbacks();
    mp_profile_card_next_step = 3;
    return 1;
}
