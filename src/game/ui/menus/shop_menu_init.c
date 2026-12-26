#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void text_format_signed_number(void *, s32, s32);
extern s32 asset_cache_request(void *, s32);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32, s32);
extern s32 ui_anim_set_visible(void *arg0, s8 arg1);
extern void ui_anim_set_rect_from_element(s32 param_a, s32 source, s64 param_b);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern void ui_list_set_validator(void *, void *);
extern s32 ui_id_offset(void *, s32);
extern void shop_menu_init_gui(void);
extern void gui_element_set_image_index(s32, u16);
extern void gui_group_append_element(s32, s32);
extern s32 gui_image_set_source(s32, s32);
extern void shop_menu_draw_row(void);
extern void shop_menu_row_is_item(void);
extern s32 player_progress[];
extern char D_1CDAC0[];
extern s32 shop_menu_widgets_short;
extern s32 shop_menu_short[];

/* Initialize the single entry at `shop_menu_short` and register its handles. */
void shop_menu_init(void) {
    s32 *p;
    s32 key;

    shop_menu_short[0] = 0;
    shop_menu_init_gui();
    p = &shop_menu_short[0x130C / 4];
    ui_list_init_with_callback(p, &shop_menu_short[0xD0C / 4], 0x40, shop_menu_draw_row, 0x2E, 1);
    ui_list_set_validator(p, shop_menu_row_is_item);
    ui_anim_set_rect_from_element((s32)p, ui_id_offset(&shop_menu_widgets_short, 0xF), 0);
    ui_anim_set_visible(p, 1);
    gui_group_append_element(shop_menu_widgets_short, p[0x2C / 4]);
    ui_window_set_rect_from_element(0, 0, ui_id_offset(&shop_menu_widgets_short, 0x10));
    ui_windows_set_count(0, 1);
    key = shop_menu_widgets_short;
    ui_box_attach_before(0, 0, key, ui_id_offset(&shop_menu_widgets_short, 0x10), 0);
    shop_menu_short[0x1388 / 4] = player_progress[0];
    text_format_signed_number(&shop_menu_short[0x1378 / 4], player_progress[0], 0);
    shop_menu_short[0x138C / 4] = asset_cache_request(D_1CDAC0, -1);
    gui_element_set_image_index(ui_id_offset(&shop_menu_widgets_short, 2), 1);
    gui_image_set_source(ui_id_offset(&shop_menu_widgets_short, 2), shop_menu_short[0x138C / 4]);
    shop_menu_short[0x1390 / 4] = asset_cache_request(D_1CDAC0 - 8, -1);
    gui_element_set_image_index(ui_id_offset(&shop_menu_widgets_short, 1), 1);
    gui_image_set_source(ui_id_offset(&shop_menu_widgets_short, 1), shop_menu_short[0x1390 / 4]);
    shop_menu_short[0x1394 / 4] = asset_cache_request(D_1CDAC0 + 0x3E8, -1);
    gui_element_set_image_index(ui_id_offset(&shop_menu_widgets_short, 9), 1);
    gui_image_set_source(ui_id_offset(&shop_menu_widgets_short, 9), shop_menu_short[0x1394 / 4]);
    shop_menu_short[1] = 7;
}
