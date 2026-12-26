#include "pal/resident_selection_menu.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef void (*Renderer)(PalSelectionMenuList *, PalSelectionMenuRow *, s32);
typedef s32 (*Predicate)(s32);
extern s32 vendor_menu_widgets;
extern s32 player_progress[];
extern u8 D_001CDB40[];
extern void vendor_menu_create_widgets(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_image_index(s32, u32);
extern void ui_list_init_with_callback(PalSelectionMenuList *, PalSelectionMenuRow *, s32, Renderer, s32, s32);
extern void vendor_menu_draw_row(PalSelectionMenuList *, PalSelectionMenuRow *, s32);
extern void ui_list_set_validator(PalSelectionMenuList *, Predicate);
extern s32 vendor_menu_row_selectable(s32);
extern void ui_anim_set_rect_from_element(PalSelectionMenuList *, s32, s32);
extern void ui_anim_set_visible(PalSelectionMenuList *, s32);
extern s32 gui_group_append_element(s32, s32);
extern void ui_window_set_rect_from_element_pal(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern s32 text_format_signed_number(char *, s32, s32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(u32, u32);

/* Builds the shop screen: creates its widgets and item list, shows the bolt count and loads four
   images. */
void vendor_menu_init(void)
{
    PalSelectionMenu *state = &vendor_menu;
    PalSelectionMenuList *list = &state->list;
    s32 group;
    u32 descriptor, endDescriptor;
    state->phase = 0;
    vendor_menu_create_widgets();
    gui_element_set_image_index(ui_id_offset_pal(&vendor_menu_widgets, 4), 1);
    ui_list_init_with_callback(list, state->rows, 64, vendor_menu_draw_row, 44, 1);
    ui_list_set_validator(list, vendor_menu_row_selectable);
    ui_anim_set_rect_from_element(list, ui_id_offset_pal(&vendor_menu_widgets, 15), 0);
    ui_anim_set_visible(list, 1);
    gui_group_append_element(vendor_menu_widgets, list->handle);
    ui_window_set_rect_from_element_pal(0, 0, ui_id_offset_pal(&vendor_menu_widgets, 16));
    ui_windows_set_count(0, 1);
    group = vendor_menu_widgets;
    ui_box_attach_before(0, 0, group, ui_id_offset_pal(&vendor_menu_widgets, 16), 0);
    state->value = player_progress[0];
    text_format_signed_number(state->text, state->value, 0);
    descriptor = (u32)D_001CDB40;
    endDescriptor = descriptor + 0x70;
    state->resources[0] = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&vendor_menu_widgets, 2), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&vendor_menu_widgets, 2), state->resources[0]);
    state->resources[1] = asset_cache_request_pal((void *)(descriptor - 8), -1);
    gui_element_set_image_index(ui_id_offset_pal(&vendor_menu_widgets, 1), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&vendor_menu_widgets, 1), state->resources[1]);
    state->resources[2] = asset_cache_request_pal((void *)endDescriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&vendor_menu_widgets, 10), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&vendor_menu_widgets, 10), state->resources[2]);
    state->resources[3] = asset_cache_request_pal((void *)endDescriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&vendor_menu_widgets, 9), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&vendor_menu_widgets, 9), state->resources[3]);
    state->flag = 0;
    state->dirty = 7;
}
