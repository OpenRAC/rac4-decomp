#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void save_select_init(void);
extern s32 save_slot_is_selectable(s32);
extern s32 save_slot_is_used(s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_image_set_source(s32, s32);
extern s32 asset_cache_request(void *, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_box_hide(s32, s32);
extern void ui_box_set_corners(s32, s32, s32);
extern void ui_box_show(s32, s32);
extern void save_select_place_cursor(s32);
extern void difficulty_menu_clear(void);
extern void save_dialog_dismiss_popup(void);

typedef struct {
    s32 bolts_text, time_text, date_text, level_text, picture, f14, challenge_icon, empty_text;
} SaveSlotWidgets;
typedef struct {
    u8 pad[0x34];
    SaveSlotWidgets r[4];
} MemcardState;
typedef struct {
    char s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;
typedef struct {
    s32 state, selected_slot, f8, fC, f10, title_picture;
} State;

extern MemcardState memcard_state;
extern SaveSlotWidgets save_select_slot_widgets[];
extern Desc save_slot_level_image_assets[];
extern Desc save_select_image_asset[];
extern s32 save_select_gui;
extern Slot save_slot_widgets[];
extern State save_dialog;
s32 save_menu_mode = -1;

/* Builds the four slot panels of the memory card screen: names, hidden widgets, pictures, then the shared title pictures. */
void save_select_create_slot_panels(void) {
    s32 i;
    s32 title;
    Desc *desc;

    save_select_init();
    save_dialog.selected_slot = -1;
    if (save_menu_mode == 0) {
        save_dialog.state = 0x14;
    } else {
        save_dialog.state = 4;
    }
    for (i = 0; i < 4; i++) {
        if (save_slot_is_selectable(i) && save_dialog.selected_slot == -1) {
            save_dialog.selected_slot = i;
        }
        gui_element_set_text(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].bolts_text), save_slot_widgets[i].s[0]);
        gui_element_set_text(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].time_text), save_slot_widgets[i].s[1]);
        gui_element_set_text(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].date_text), save_slot_widgets[i].s[2]);
        gui_element_set_text(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].level_text), save_slot_widgets[i].s[3]);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].bolts_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].time_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].date_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].level_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].empty_text), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].challenge_icon), 0);
        save_slot_widgets[i].h =
            asset_cache_request(save_slot_is_used(i) ? &save_slot_level_image_assets[memcard_state.r[i].bolts_text % 20] : &save_slot_level_image_assets[16 + i], -1);
        gui_element_set_image_index(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].picture), 1);
        gui_image_set_source(ui_id_offset(&save_select_gui, save_select_slot_widgets[i].picture), save_slot_widgets[i].h);
    }
    ui_window_set_rect_from_element(0, 0, ui_id_offset(&save_select_gui, 0xC));
    ui_windows_set_count(0, 1);
    title = save_select_gui;
    ui_box_attach_before(0, 0, title, ui_id_offset(&save_select_gui, 0xC), 0);
    if (save_dialog.selected_slot == -1) {
        ui_box_hide(0, 0);
    } else {
        ui_box_set_corners(0, 0, 1);
        ui_box_show(0, 0);
    }
    save_select_place_cursor(save_dialog.selected_slot);
    desc = save_select_image_asset;
    save_dialog.f10 = asset_cache_request(desc, -1);
    gui_element_set_image_index(ui_id_offset(&save_select_gui, 7), 1);
    gui_image_set_source(ui_id_offset(&save_select_gui, 7), save_dialog.f10);
    save_dialog.title_picture = asset_cache_request(desc - 12, -1);
    gui_element_set_image_index(ui_id_offset(&save_select_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&save_select_gui, 1), save_dialog.title_picture);
    difficulty_menu_clear();
    save_dialog_dismiss_popup();
}
