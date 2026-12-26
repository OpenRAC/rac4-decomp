#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void net_reset_game_data();
extern s32 mp_screen_input_selected_widget();
extern s32 mp_menu_play_sound(s32 identifier);
extern void mp_game_leave(void *);
extern s32 mp_session;
extern s32 *mp_menu_manager;

/* Handles input on the results screen. Back leaves for screen 0x17 after shutting down the
   match; other buttons go to the base menu handler. Returns 1 when the event is used up. */
s32 mp_results_input(s32 menu, s32 button) {
    s32 temp_s1;
    s32 next_screen;
    s32 handled;
    s32 *context;

    context = mp_menu_manager;
    handled = 0;
    next_screen = 0x18;
    temp_s1 = ((s32 *)mp_session)[18];
    if (button == 5) {
        next_screen = 0x17;
        handled = 1;
    }
    if (next_screen != 0x18) {
        net_reset_game_data();
        mp_game_leave((void *)temp_s1);
        mp_menu_play_sound(0x13);
        context[70] = next_screen;
        handled = 1;
    }
    if (handled == 0) {
        handled = mp_screen_input_selected_widget(menu, button);
    }
    return handled;
}
