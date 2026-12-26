#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void streamed_texture_bank_switch(int arg0);
extern void streamed_class_request(int arg0);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void ui_list_get_selected_rect(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void skin_menu_place_views(s32);
extern s32 mission_points_earned(void);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern const char skin_menu_blank_text[];
extern s32 skin_menu_widgets;
extern u8 skin_menu[];
extern u8 skin_menu_list[];

/* Shows the description of the highlighted entry, moves the highlight box, previews its skin on
   the matching character and clears dirty bit 2. */
void skin_menu_show_selected(void) {
    u8 *list;
    u8 *row;
    u8 *item;
    char *screen;
    s32 selected;
    s32 widget;
    f32 x, y, z, w;

    list = skin_menu_list;
    if (*(s32 *)(list + 0x50) != 0) {
        selected = *(s32 *)(list + 0x54);
        row = 0;
        if (selected >= 0) {
            row = (u8 *)*(s32 *)(list + 0x34) + selected * 0x18;
        }
        item = *(u8 **)(row + 8);
        if (mission_points_earned() >= *(s32 *)(item + 8)) {
            widget = ui_id_offset(&skin_menu_widgets, 0x17);
            gui_element_set_text(widget, text_get(*(s32 *)(item + 0xC)));
            widget = ui_id_offset(&skin_menu_widgets, 0x12);
            gui_element_set_text(widget, text_get(*(s32 *)(item + 0x14)));
        } else {
            widget = ui_id_offset(&skin_menu_widgets, 0x17);
            gui_element_set_text(widget, text_get(0x16F));
            widget = ui_id_offset(&skin_menu_widgets, 0x12);
            gui_element_set_text(widget, text_get(0x16F));
        }
        ui_list_get_selected_rect(skin_menu_list, &x, &y, &z, &w);
        ui_box_set_rect(0, 0, 0, x, y, z, w);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            if (*(s32 *)(skin_menu_list + 0x94) == 0) {
                streamed_texture_bank_switch(*(s32 *)(item + 4));
            } else {
                streamed_class_request(*(s32 *)(item + 4));
            }
        } else {
            streamed_texture_bank_switch(*(s32 *)(item + 4));
        }
        skin_menu_place_views(*(s32 *)(item + 4));
    } else {
        widget = ui_id_offset(&skin_menu_widgets, 0x12);
        gui_element_set_text(widget, text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&skin_menu_widgets, 0x17), (u32)skin_menu_blank_text);
    }
    screen = skin_menu;
    *(s32 *)(screen + 4) &= ~2;
}
