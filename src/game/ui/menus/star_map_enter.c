#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void ui_boxes_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_anim_set_visible(void *, s32);
extern void ui_anim_set_rect_from_element(void *, s32, s32);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void star_map_build(void);
extern s32 gui_context_current(void);
extern void gui_group_append_element(s32, s32);
extern void destination_list_entry_update(void);
extern s32 star_map_page_short;
extern u8 star_map_menus_short[];
/* Builds the star map screen for the current player: creates the destination list and selector
   and sets the record to state 0 with all redraw flags set. */
void star_map_enter(void) {
    s32 page;
    s32 player = gui_context_current();
    u8 *menu = player * 0x258 + star_map_menus_short;
    u8 *list;
    *(f32 *)(menu + 0x10) = 0.9f;
    list = menu + 0x1EC;
    star_map_build();
    ui_list_init_with_callback(list, menu + 0x24, 0x13, destination_list_entry_update, 0x32, 1);
    gui_group_append_element(star_map_page_short, *(s32 *)(list + 0x2C));
    ui_anim_set_rect_from_element(list, ui_id_offset(&star_map_page_short, 8), 1);
    ui_anim_set_visible(list, 1);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&star_map_page_short, 0xC));
    ui_windows_set_count(player, 1);
    page = star_map_page_short;
    ui_box_attach_before(player, 0, page, ui_id_offset(&star_map_page_short, 0xC), 0);
    ui_boxes_set_count(player, 1);
    *(s32 *)(menu + 0xC) = 0;
    *(s32 *)(menu + 4) = 7;
    *(u8 *)(menu + 8) = 0;
    *(s32 *)menu = 0;
}
