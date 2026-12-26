#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec2;
typedef struct {
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    u8 d[0x40];
    s32 h;
} Slot;
typedef struct {
    u8 b[8];
} Desc;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} Menu;

extern u32 asset_cache_request_pal(void *descriptor, s32 sectorBase);
extern void ui_box_show_pal(s32 kind, s32 index);
extern void ui_box_hide_pal(s32 a, s32 b);
extern void ui_box_set_corners_pal(s32 arg0, s32 arg1, s32 arg2);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element_pal(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32 player, s32 count);
extern s32 ui_id_offset_pal(s32 *arg0, s32 arg1);
extern void save_dialog_dismiss_popup(void);
extern void save_select_place_cursor(s32 index);
extern s32 save_slot_is_used(s32 arg0);
extern s32 save_slot_is_selectable(s32 arg0);
extern void save_select_init(void);
extern void difficulty_menu_clear(void);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_image_set_source_pal(u32 id, u32 value);

extern s32 memcard_state[][8];
extern Rec2 save_select_slot_widgets[];
extern Desc save_select_image_asset[];
extern Desc save_slot_level_image_assets[];
extern s32 save_select_gui;
extern Slot save_slot_widgets[];
extern Menu save_dialog;

s32 save_menu_mode = -1;

/* Fills the four save-slot rows of the menu and selects the first used one. A used slot shows one of twenty pictures, by a
 * number of its save; an unused one shows one of the last four. */
void save_select_create_slot_panels(void) {
    s32 i;

    save_select_init();
    save_dialog.f4 = -1;
    if (!save_menu_mode)
        save_dialog.f0 = 0x14;
    else
        save_dialog.f0 = 4;
    for (i = 0; i < 4; i++) {
        if (save_slot_is_selectable(i) && save_dialog.f4 == -1)
            save_dialog.f4 = i;
        gui_element_set_text(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f0), (u32)save_slot_widgets[i].a);
        gui_element_set_text(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f4), (u32)save_slot_widgets[i].b);
        gui_element_set_text(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f8), (u32)save_slot_widgets[i].c);
        gui_element_set_text(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].fC), (u32)save_slot_widgets[i].d);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f0), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f4), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f8), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].fC), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f1C), 0);
        gui_element_set_visible(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f18), 0);
        save_slot_widgets[i].h = asset_cache_request_pal(save_slot_is_used(i) ? &save_slot_level_image_assets[memcard_state[i][13] % 20] : &save_slot_level_image_assets[16 + i], -1);
        gui_element_set_image_index(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f10), 1);
        gui_image_set_source_pal(ui_id_offset_pal(&save_select_gui, save_select_slot_widgets[i].f10), save_slot_widgets[i].h);
    }
    ui_window_set_rect_from_element_pal(0, 0, ui_id_offset_pal(&save_select_gui, 0xC));
    ui_windows_set_count(0, 1);
    {
        s32 group = save_select_gui;
        ui_box_attach_before(0, 0, group, ui_id_offset_pal(&save_select_gui, 0xC), 0);
    }
    if (save_dialog.f4 == -1) {
        ui_box_hide_pal(0, 0);
    } else {
        ui_box_set_corners_pal(0, 0, 1);
        ui_box_show_pal(0, 0);
    }
    save_select_place_cursor(save_dialog.f4);
    save_dialog.f10 = asset_cache_request_pal(save_select_image_asset, -1);
    gui_element_set_image_index(ui_id_offset_pal(&save_select_gui, 7), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&save_select_gui, 7), save_dialog.f10);
    save_dialog.f14 = asset_cache_request_pal(save_select_image_asset - 12, -1);
    gui_element_set_image_index(ui_id_offset_pal(&save_select_gui, 1), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&save_select_gui, 1), save_dialog.f14);
    difficulty_menu_clear();
    save_dialog_dismiss_popup();
}
