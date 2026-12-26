/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mp_menu_install_wait_callbacks(void);
extern s32 mp_menu_play_sound(s32 identifier);
extern s32 *mp_menu_manager[];
s32 D_002213D4 = 0;

// Sets a state value, notifies and clears a flag.
s32 mp_profile_editor_leave(void) {
    mp_menu_play_sound(0x1D);
    mp_menu_manager[0][0x118 / 4] = 0x1F;
    mp_menu_install_wait_callbacks();
    D_002213D4 = 0;
    return 1;
}
