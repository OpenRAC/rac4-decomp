#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct OptionsMenuState {
    s32 f0;
    s32 selected_tab;
    s32 first_image_handle;
    s32 second_image_handle;
} OptionsMenuState;

typedef struct OptionsTabEntry {
    void (*fn)(s32);
    s32 pad[4];
} OptionsTabEntry;

extern void index_step_next(s32 *current, s32 count, void (*predicate)(void));
extern s32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32 player, s32 count);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void options_menu_highlight_tab(void);
extern void options_menu_show_selected_tab(void);
extern void options_menu_build(void);
extern void options_menu_tab_enabled(void);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_image_set_source(u32 id, u32 value);

extern OptionsTabEntry options_menu_row_handlers[];
extern u8 D_001CDAA0[];
extern s32 options_menu_page;
extern OptionsMenuState options_menu_states[];

/* Builds the six-tab options page for the current player: creates it, loads its two images, lets
   every tab draw itself, selects the first enabled tab and sets up the page's selector and
   buttons. */
void options_menu_enter(void) {
    s32 player;
    OptionsMenuState *state;
    s32 page;

    player = gui_context_current();
    state = &options_menu_states[player];
    options_menu_build();
    state->first_image_handle = asset_cache_request(D_001CDAA0, -1);
    gui_element_set_image_index(ui_id_offset(&options_menu_page, 1), 1);
    gui_image_set_source(ui_id_offset(&options_menu_page, 1), state->first_image_handle);
    state->second_image_handle = asset_cache_request(D_001CDAA0 + 0x18, -1);
    gui_element_set_image_index(ui_id_offset(&options_menu_page, 2), 1);
    gui_image_set_source(ui_id_offset(&options_menu_page, 2), state->second_image_handle);
    state->f0 = 1;
    state->selected_tab = 0;
    do {
        options_menu_highlight_tab();
        options_menu_row_handlers[state->selected_tab].fn(0);
        state->selected_tab++;
    } while (state->selected_tab < 6);
    index_step_next(&state->selected_tab, 6, options_menu_tab_enabled);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&options_menu_page, 0x10));
    ui_windows_set_count(player, 1);
    page = options_menu_page;
    ui_box_attach_before(player, 0, page, ui_id_offset(&options_menu_page, 0x10), 0);
    ui_boxes_set_count(player, 1);
    options_menu_show_selected_tab();
}
