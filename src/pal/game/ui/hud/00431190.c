#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_state;

s32 gui_context_current_pal(void);
s32 gui_element_exists_pal(s32 arg0);
s32 gui_element_set_alpha_pal(s32 arg0, f32 arg1);

/* In the given menu context, sets the value on 20 consecutive elements (0x1D0001 onwards) when
   it lies between 0 and 1, then restores the previous context. */
void func_00431190(s32 context, f32 value)
{
    s32 previous_context;
    s32 i;

    previous_context = gui_context_current_pal();
    gui_context_select_pal(context);
    if (gui_element_exists_pal(0x1D0000) == 0) {
        gui_context_select_pal(previous_context);
        return;
    }
    if (game_state == 0) {
        for (i = 0; i < 0x14; i++) {
            if (value <= 0.0f) {
                continue;
            }
            if (value < 1.0f) {
                gui_element_set_alpha_pal(0x1D0001 + i, value);
            }
        }
    }
    gui_context_select_pal(previous_context);
}
