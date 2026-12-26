#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_player_get_anim_frame(u32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern void gui_context_set_anim_frame(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern u8 tip_menu_row_format[];
extern s32 tip_menu_gui_short;
extern u8 tip_menu_prompt_text[];

/* Creates the widget group of the current player's tip list and fills its title and prompt
   texts. */
// Sets up the group at `tip_menu_gui_short` for the current index, then registers the two resource handles.
void tip_menu_init_widgets(void)
{
    u8 *grp;
    u8 *aux;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s0_2;

    temp_s0 = gui_context_current();
    gui_layout_instantiate(&tip_menu_gui_short, 0x1D, -1);
    gui_set_page_root(0xF, tip_menu_gui_short);
    gui_context_set_anim_frame(&tip_menu_gui_short, -1, (f32) ui_player_get_anim_frame(temp_s0));
    grp = tip_menu_prompt_text;
    aux = tip_menu_row_format;
    temp_s2 = text_get(0x234F);
    libc_sprintf((s8 *) grp, (s8 *) aux, temp_s2, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&tip_menu_gui_short, 0xB), (u32) grp);
    temp_s0_2 = ui_id_offset(&tip_menu_gui_short, 0xC);
    gui_element_set_text(temp_s0_2, text_get(0x235F));
}
