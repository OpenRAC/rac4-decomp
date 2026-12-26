#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 asset_cache_request(void *, s32);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32, s32);
extern s32 ui_anim_set_visible(void *arg0, s8 arg1);
extern void ui_anim_set_rect_from_element(s32 param_a, s32 source, s64 param_b);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern void ui_list_set_validator(void *, void *);
extern s32 ui_id_offset(void *, s32);
extern void skin_menu_init_gui(void);
extern void gui_element_set_image_index(s32, u16);
extern void gui_group_append_element(s32, s32);
extern s32 gui_image_set_source(s32, s32);
extern void skin_menu_draw_row(void);
extern void skin_menu_can_afford_row(void);
extern s32 player_progress[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern char D_001CDAC0[];
extern s32 skin_menu_widgets;
typedef struct {
    s32 state;
    s32 flags;
    u8 pad8[0xD0C - 0x8];
    u8 list_rows[0x130C - 0xD0C];
    s32 list[0x6C / 4];
    u8 unk1378;
    u8 unk1379;
    u8 pad137A[0x1388 - 0x137A];
    s32 unk1388;
    s32 first_picture;
    s32 second_picture;
    s32 third_picture;
    s32 unk1398;
    s32 fourth_picture;
    s32 swap_down;
    u8 is_swapping;
    u8 unk13A5;
    u8 pad13A6[0x13B4 - 0x13A6];
    s32 first_skin;
    s32 second_skin;
    u8 unk13BC;
    u8 pad13BD[0x13E4 - 0x13BD];
} SkinMenu;

extern SkinMenu skin_menu;

/* Builds the skin screen: remembers the current skins, sets up the gui, the list with its row
   and validator callbacks and the pictures. */
void skin_menu_init(void) {
    s32 *list;
    s32 gui;
    s16 *save_halfwords = (s16 *)player_progress;

    skin_menu.state = 0;
    skin_menu.unk13A5 = 1;
    skin_menu.first_skin = save_halfwords[0x12 / 2];
    skin_menu.swap_down = 0;
    skin_menu.unk13BC = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        skin_menu.second_skin = save_halfwords[0x34 / 2];
    }
    skin_menu_init_gui();
    list = skin_menu.list;
    ui_list_init_with_callback(list, skin_menu.list_rows, 0x40, skin_menu_draw_row, 0x2E, 1);
    ui_list_set_validator(list, skin_menu_can_afford_row);
    ui_anim_set_rect_from_element((s32)list, ui_id_offset(&skin_menu_widgets, 0xF), 0);
    ui_anim_set_visible(list, 1);
    gui_group_append_element(skin_menu_widgets, list[0x2C / 4]);
    ui_window_set_rect_from_element(0, 0, ui_id_offset(&skin_menu_widgets, 0x10));
    ui_windows_set_count(0, 1);
    gui = skin_menu_widgets;
    ui_box_attach_before(0, 0, gui, ui_id_offset(&skin_menu_widgets, 0x10), 0);
    skin_menu.unk1378 = 0x30;
    skin_menu.unk1388 = 0;
    skin_menu.unk1379 = 0;
    skin_menu.first_picture = asset_cache_request(D_001CDAC0, -1);
    gui_element_set_image_index(ui_id_offset(&skin_menu_widgets, 2), 1);
    gui_image_set_source(ui_id_offset(&skin_menu_widgets, 2), skin_menu.first_picture);
    skin_menu.second_picture = asset_cache_request(D_001CDAC0 - 8, -1);
    gui_element_set_image_index(ui_id_offset(&skin_menu_widgets, 1), 1);
    gui_image_set_source(ui_id_offset(&skin_menu_widgets, 1), skin_menu.second_picture);
    skin_menu.third_picture = asset_cache_request(D_001CDAC0 + 0x3E8, -1);
    gui_element_set_image_index(ui_id_offset(&skin_menu_widgets, 9), 1);
    gui_image_set_source(ui_id_offset(&skin_menu_widgets, 9), skin_menu.third_picture);
    skin_menu.fourth_picture = asset_cache_request(D_001CDAC0 + 0x70, -1);
    gui_element_set_image_index(ui_id_offset(&skin_menu_widgets, 0xA), 1);
    gui_image_set_source(ui_id_offset(&skin_menu_widgets, 0xA), skin_menu.fourth_picture);
    skin_menu.flags = 7;
}
