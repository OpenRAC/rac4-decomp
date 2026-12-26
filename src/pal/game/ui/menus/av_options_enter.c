#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef void (*Action)(s32);
typedef s32 (*Predicate)(s32);
typedef struct State {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
    s32 third;
} State;
extern u8 D_0030A490[];
extern u8 av_options_image_assets[];
extern u8 av_options_row_actions[];
extern s32 av_options_page;
extern s32 gui_context_current_pal(void);
extern void av_options_build(void);
extern s32 asset_cache_request_pal(void *descriptor, s32 owner);
extern s32 ui_id_offset_pal(s32 *group, s32 index);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 gui_image_set_source_pal(u32 handle, u32 resource);
extern void av_options_highlight_tab(void);
extern s32 index_step_next(s32 *selected, s32 count, Predicate predicate);
extern s32 av_options_tab_enabled(s32 index);
extern void ui_window_set_rect_from_element_pal(s32 context, s32 index, s32 handle);
extern void ui_windows_set_count(s32 context, s32 count);
extern void ui_box_attach_before(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void ui_boxes_set_count(s32 context, s32 count);
extern void av_options_show_selection(void);

/* Builds the eight-tab display and sound options page for the current player: loads its three
   images, lets every tab draw itself and selects the first enabled one. */
void av_options_enter(void)
{
    s32 player = gui_context_current_pal();
    State *state = (State *)((u32)player * 20 + (u32)D_0030A490);
    u32 descriptor;
    Action action;
    s32 group;

    av_options_build();
    descriptor = (u32)av_options_image_assets;
    state->first = asset_cache_request_pal((void *)descriptor, -1);
    descriptor += 8;
    gui_element_set_image_index(ui_id_offset_pal(&av_options_page, 7), 1);
    gui_image_set_source_pal((u32)ui_id_offset_pal(&av_options_page, 7), (u32)state->first);
    state->second = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&av_options_page, 4), 1);
    gui_image_set_source_pal((u32)ui_id_offset_pal(&av_options_page, 4), (u32)state->second);
    state->third = asset_cache_request_pal((void *)(descriptor - 0x18), -1);
    gui_element_set_image_index(ui_id_offset_pal(&av_options_page, 1), 1);
    gui_image_set_source_pal((u32)ui_id_offset_pal(&av_options_page, 1), (u32)state->third);
    state->phase = 1;
    state->selected = 0;
    do {
        av_options_highlight_tab();
        action = *(Action *)((u32)av_options_row_actions + (u32)state->selected * 20);
        action(0);
        state->selected = (s32)((u32)state->selected + 1);
    } while (state->selected < 7);
    index_step_next(&state->selected, 7, av_options_tab_enabled);
    ui_window_set_rect_from_element_pal(player, 0, ui_id_offset_pal(&av_options_page, 0x12));
    ui_windows_set_count(player, 1);
    group = av_options_page;
    ui_box_attach_before(player, 0, group, ui_id_offset_pal(&av_options_page, 0x12), 0);
    ui_boxes_set_count(player, 1);
    av_options_show_selection();
}
