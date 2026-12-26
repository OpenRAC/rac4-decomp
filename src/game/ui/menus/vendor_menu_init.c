#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern void text_format_signed_number(void *, s32, s32);
extern s32 asset_cache_request(void *, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern s32 ui_anim_set_visible(void *arg0, s8 arg1);
extern void ui_anim_set_rect_from_element(s32, s32, s64);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern void ui_list_set_validator(void *, void *);
extern s32 ui_id_offset(void *, s32);
extern void vendor_menu_create_widgets(void);
extern void gui_element_set_image_index(s32, u16);
extern void gui_group_append_element(s32, s32);
extern s32 gui_image_set_source(s32, s32);
extern s32 player_progress[];
extern u8 D_001CDAC0[];
extern s32 vendor_menu_widgets;
extern u8 vendor_menu[];
extern void vendor_menu_draw_row(void);
extern void vendor_menu_row_selectable(void);
/* Builds the shop screen: creates its widgets and item list, shows the bolt count and loads four
   images. */
void vendor_menu_init(void) {
    u8 *temp_s2;
    u8 *base;
    s32 temp_s0_2;
    u8 *list;

    *(s32 *)(vendor_menu + 0x0) = 0;
    list = vendor_menu + 0x130C;
    vendor_menu_create_widgets();
    gui_element_set_image_index(ui_id_offset(&vendor_menu_widgets, 4), 1);
    ui_list_init_with_callback(list, vendor_menu + 0xD0C, 0x40, vendor_menu_draw_row, 0x2C, 1);
    ui_list_set_validator(list, &vendor_menu_row_selectable);
    ui_anim_set_rect_from_element((s32)list, ui_id_offset(&vendor_menu_widgets, 0xF), 0);
    ui_anim_set_visible(list, 1);
    gui_group_append_element(vendor_menu_widgets, *(s32 *)(list + 0x2C));
    ui_window_set_rect_from_element(0, 0, ui_id_offset(&vendor_menu_widgets, 0x10));
    ui_windows_set_count(0, 1);
    temp_s0_2 = vendor_menu_widgets;
    ui_box_attach_before(0, 0, temp_s0_2, ui_id_offset(&vendor_menu_widgets, 0x10), 0);
    *(s32 *)(vendor_menu + 0x1388) = (s32) player_progress[0];
    text_format_signed_number(vendor_menu + 0x1378, player_progress[0], 0);
    base = D_001CDAC0;
    temp_s2 = base + 0x70;
    *(s32 *)(vendor_menu + 0x1390) = asset_cache_request(base, -1);
    gui_element_set_image_index(ui_id_offset(&vendor_menu_widgets, 2), 1);
    gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 2), *(s32 *)(vendor_menu + 0x1390));
    *(s32 *)(vendor_menu + 0x1394) = asset_cache_request(base - 8, -1);
    gui_element_set_image_index(ui_id_offset(&vendor_menu_widgets, 1), 1);
    gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 1), *(s32 *)(vendor_menu + 0x1394));
    *(s32 *)(vendor_menu + 0x1398) = asset_cache_request(temp_s2, -1);
    gui_element_set_image_index(ui_id_offset(&vendor_menu_widgets, 0xA), 1);
    gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 0xA), *(s32 *)(vendor_menu + 0x1398));
    *(s32 *)(vendor_menu + 0x139C) = asset_cache_request(temp_s2, -1);
    gui_element_set_image_index(ui_id_offset(&vendor_menu_widgets, 9), 1);
    gui_image_set_source(ui_id_offset(&vendor_menu_widgets, 9), *(s32 *)(vendor_menu + 0x139C));
    vendor_menu[0x13AA] = 0;
    *(s32 *)(vendor_menu + 0x4) = 7;
}
