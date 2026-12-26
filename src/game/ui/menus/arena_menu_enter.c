#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
void ui_boxes_set_count(s32, s32);
void ui_box_attach_before(s32, s32, s32, s32, s32);
void ui_window_set_rect_from_element(s32, s32, s32);
void ui_windows_set_count(s32, s32);
void ui_anim_set_visible(void *, s32);
void ui_anim_set_rect_from_element(void *, s32, s32);
void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
void ui_list_set_validator(void *, void *);
s32 ui_id_offset(s32 *, s32);
void arena_menu_build();
s32 gui_context_current();
void gui_group_append_element(s32, s32);
extern s32 arena_menu_page_short;
typedef struct { s32 state; s32 redraw_flags; s32 f8; u8 fC; } ArenaMenu;
extern u8 arena_menus_short[];
extern void arena_menu_draw_row(void);
extern void arena_menu_row_selectable(void);
/* Builds the challenge list screen for the current player, creates its scrolling list and
   selector, and sets the record to state 0 with all redraw flags set. */
void arena_menu_enter(void) {
    s32 page;
    s32 player;
    u8 *menu;
    u8 *list;

    player = gui_context_current();
    menu = (player * 0x534) + arena_menus_short;
    arena_menu_build();
    list = menu + 0x4C8;
    ui_list_init_with_callback(list, menu + 0x18, 0x32, arena_menu_draw_row, 0x30, 1);
    gui_group_append_element(arena_menu_page_short, *(s32 *)(list + 0x2C));
    ui_list_set_validator(list, &arena_menu_row_selectable);
    ui_anim_set_rect_from_element(list, ui_id_offset(&arena_menu_page_short, 0xE), 1);
    ui_anim_set_visible(list, 1);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&arena_menu_page_short, 0xF));
    ui_windows_set_count(player, 1);
    page = arena_menu_page_short;
    ui_box_attach_before(player, 0, page, ui_id_offset(&arena_menu_page_short, 0xF), 0);
    ui_boxes_set_count(player, 1);
    ((ArenaMenu *)menu)->state = 0;
    ((ArenaMenu *)menu)->redraw_flags = 7;
    ((ArenaMenu *)menu)->fC = 0;
    ((ArenaMenu *)menu)->f8 = 0;
}
