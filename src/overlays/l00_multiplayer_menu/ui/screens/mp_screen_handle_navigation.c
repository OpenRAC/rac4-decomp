/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_screen_next_selectable(void *, s32);
extern s32 mp_screen_previous_selectable(void *, s32);
extern void mp_screen_set_selection(void *, s32, s32);
extern s32 mp_screen_validate_selection(void *arg0);
extern void mp_screen_play_sound(void *arg0, s32 arg1);
extern u8 *mp_menu_manager;

/* Handles a screen's common input: 2 and 1 move to the next or previous selectable widget with a
   sound, 5 requests page 0x2A to go back. Returns 1 when the input was used. */
s32 mp_screen_handle_navigation(void *screen, s32 input) {
    s32 slot;
    mp_screen_validate_selection(screen);
    if (input == 2) {
        slot = mp_screen_next_selectable(screen, -1);
        if (slot != -1) {
            mp_screen_play_sound(screen, 0);
        }
        mp_screen_set_selection(screen, slot, 2);
        return 1;
    }
    if (input == 1) {
        slot = mp_screen_previous_selectable(screen, -1);
        if (slot != -1) {
            mp_screen_play_sound(screen, 0);
        }
        mp_screen_set_selection(screen, slot, 1);
        return 1;
    }
    if (input == 5) {
        *(s32 *)(mp_menu_manager + 0x118) = 0x2A;
        return 1;
    }
    return 0;
}
