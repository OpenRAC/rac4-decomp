#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14];
    s32 unk1C;
    u8 pad20[0x44];
} Unk004CC7D8Record;

extern Unk004CC7D8Record item_select_screens[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 item_select_gui;
extern u8 item_select_local_play_image_asset[];
extern s32 item_select_icon_widgets[];

extern s32 gui_context_current_pal(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void gui_element_set_image_index(s32, s32);
extern s32 asset_cache_request_pal(void *, s32);
extern void gui_image_set_source_pal(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 item_select_is_available(s32);
extern void gui_element_set_color(s32, u32);
extern s32 item_select_get_icon(s32);
extern void item_select_update_extra_icons(s32);

/* Shows the icon of each of the eight item slots that is available, greyed out when the online
   rules disallow it, and selects the first usable one (slot 8 if none). */
void item_select_fill_icons(void) {
    s32 index;
    Unk004CC7D8Record *rec;
    s32 i;
    s32 *table;
    s32 one;

    index = gui_context_current_pal();
    rec = (Unk004CC7D8Record *)((u32)item_select_screens + (u32)(index * 0x64));
    if (is_online_game == 0 && D_0021EE58 == 1) {
        gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, 0x35), 1);
        rec->unk1C = asset_cache_request_pal(item_select_local_play_image_asset, -1);
        gui_image_set_source_pal(ui_id_offset_pal(&item_select_gui, 0x35), rec->unk1C);
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, 0x35), 1);
    } else {
        gui_element_set_visible(ui_id_offset_pal(&item_select_gui, 0x35), 0);
    }
    i = 0;
    table = item_select_icon_widgets;
    one = 1;
    for (; i < 8; i++) {
        if (item_select_is_available(i)) {
            gui_element_set_visible(ui_id_offset_pal(&item_select_gui, *table), 1);
            if (is_online_game == 0 && D_0021EE58 == one && i < 4) {
                gui_element_set_color(ui_id_offset_pal(&item_select_gui, *table), 0x80404040u);
                gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, *table), 0x754B);
            } else {
                if (rec->unk4 < 0) {
                    rec->unk4 = i;
                }
                gui_element_set_color(ui_id_offset_pal(&item_select_gui, *table), 0x80808080u);
                gui_element_set_image_index(ui_id_offset_pal(&item_select_gui, *table), item_select_get_icon(i));
            }
        } else {
            gui_element_set_visible(ui_id_offset_pal(&item_select_gui, *table), 0);
        }
        table++;
    }
    if (rec->unk4 < 0) {
        rec->unk4 = 8;
    }
    item_select_update_extra_icons(index);
}
