#include "pal/menu_selection_0030A260.h"
#include "names/pal/game.h"

extern s32 gui_context_current(void);

void options_menu_step_tab_value(s32 arg0) {
    PalResidentOptionState *state = pal_resident_option_state(gui_context_current());
    u32 direction = 0xFFFFFFFF;

    if (arg0 == 0) {
        direction = 1;
    }
    D_L00_004CA688[state->selected].action((s32)direction);
}
