#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game, D_0021EDD8;
extern s32 item_select_gui;
extern s32 D_003D2768[], D_003D2738[];
extern s32 ui_id_offset(s32 *, s32);
extern void func_004CD620(s32);
extern s32 gui_context_current(void);
extern void func_0049C158(s32, s32, s32, s32);
extern s32 gui_element_set_color(s32, u32);

/* Set the selection's alpha and resource color for the current slot. */
void func_004CC148(s32 selection)
{
    s32 active = 1;
    s32 index;
    if (is_online_game || D_0021EDD8 != 1)
        active = selection >= 8;
    func_004CD620(active);
    index = gui_context_current();
    func_0049C158(index, 0, ui_id_offset(&item_select_gui, D_003D2768[selection]), 0);
    gui_element_set_color(ui_id_offset(&item_select_gui, D_003D2738[selection]), 0x80D0D0D0u);
}
