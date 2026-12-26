#include "pal/menu_selection_0030A260.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*Predicate)(s32 index);
extern u8 D_001CDB20[];
extern s32 options_menu_page;
extern s32 gui_context_current(void);
extern void options_menu_build(void);
extern s32 asset_cache_request_pal(void *descriptor, s32 owner);
extern s32 ui_id_offset_pal(s32 *group, s32 index);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 gui_image_set_source_pal(u32 handle, u32 resource);
extern void options_menu_highlight_tab(void);
extern s32 index_step_next(s32 *selected, s32 count, Predicate predicate);
extern s32 options_menu_tab_enabled(s32 index);
extern void ui_window_set_rect_from_element_pal(s32 context, s32 index, s32 handle);
extern void ui_windows_set_count(s32 context, s32 count);
extern void ui_box_attach_before(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void ui_boxes_set_count(s32 context, s32 count);
extern void options_menu_show_selected_tab(void);

/* Builds the six-tab options page for the current player: creates it, loads its two images, lets
   every tab draw itself, selects the first enabled tab and sets up the page's selector and
   buttons. */
void options_menu_enter(void)
{
    s32 context = gui_context_current();
    PalResidentOptionState *state = pal_resident_option_state(context);
    u32 descriptor;
    PalResidentOptionAction action;
    s32 group;

    options_menu_build();
    descriptor = (u32)D_001CDB20;
    state->first = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&options_menu_page, 1), 1);
    gui_image_set_source_pal((u32)ui_id_offset_pal(&options_menu_page, 1), (u32)state->first);
    descriptor += 0x18;
    state->second = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&options_menu_page, 2), 1);
    gui_image_set_source_pal((u32)ui_id_offset_pal(&options_menu_page, 2), (u32)state->second);
    state->phase = 1;
    state->selected = 0;
    do {
        options_menu_highlight_tab();
        action = *(PalResidentOptionAction *)((u32)&D_L00_004CA688[0].action + (u32)state->selected * sizeof(PalResidentOption));
        action(0);
        state->selected = (s32)((u32)state->selected + 1u);
    } while (state->selected < 6);
    index_step_next(&state->selected, 6, options_menu_tab_enabled);
    ui_window_set_rect_from_element_pal(context, 0, ui_id_offset_pal(&options_menu_page, 16));
    ui_windows_set_count(context, 1);
    group = options_menu_page;
    ui_box_attach_before(context, 0, group, ui_id_offset_pal(&options_menu_page, 16), 0);
    ui_boxes_set_count(context, 1);
    options_menu_show_selected_tab();
}
