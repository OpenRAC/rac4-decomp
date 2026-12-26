#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void options_menu_handle_input(void);
extern s32 gui_context_current(void);
extern s32 gui_id_base_clear(s32 a0);
/* Declared without a size so it is addressed with lui, not $gp (-G8). */
extern s32 options_menu_states_view[];

/* Per-frame update of the options page: state 1 becomes 0, state 2 calls `gui_id_base_clear` to close,
   state 0 handles input. */
void options_menu_update(s32 screen) {
    s32 *state;
    s32 phase;

    state = &options_menu_states_view[gui_context_current() * 4];
    phase = *state;
    switch (phase) {
    case 1:
        *state = 0;
        return;
    case 2:
        gui_id_base_clear(screen);
        break;
    case 0:
        options_menu_handle_input();
        break;
    }
}
