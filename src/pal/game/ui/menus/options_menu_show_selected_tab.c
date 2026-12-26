#include "pal/menu_selection_0030A260.h"
#include "names/pal/game.h"

extern s32 D_L00_00221890;
extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
extern s32 gui_element_set_color_ntsc(s32, u32);

/* Draw the active choice and apply the selected tint to its two labels. */
void options_menu_show_selected_tab(void)
{
    s32 context = gui_context_current();
    s32 selected;

    selected = D_L00_00310060[context].selected;
    ui_box_set_rect_from_element(context, 0, ui_id_offset(&D_L00_00221890, D_L00_004CA688[selected].first), 0);
    gui_element_set_color_ntsc(ui_id_offset(&D_L00_00221890, D_L00_004CA688[selected].second), 0x80D0D0D0);
    gui_element_set_color_ntsc(ui_id_offset(&D_L00_00221890, D_L00_004CA688[selected].third), 0x80D0D0D0);
}
