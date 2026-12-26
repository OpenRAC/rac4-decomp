#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct ItemSelectMenu {
    s32 f0;
    s32 selected_item;
    s32 f8;
    u8 _pC[0x10];
    s32 f1C;
    u8 _p20[0x44];
} ItemSelectMenu;

extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void item_select_update_extra_icons(s32 id);
extern s32 item_select_is_available(s32 arg0);
extern s32 item_select_get_icon(s32 arg0);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_image_set_source(u32 id, u32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 item_select_icon_widgets[];
extern s32 item_select_local_play_image_asset[];
extern s32 item_select_gui;
extern ItemSelectMenu item_select_screens[];

/* Shows the icon of each of the eight item slots that is available, greyed out when the online
   rules disallow it, and selects the first usable one (slot 8 if none). */
void item_select_fill_icons(void) {
    s32 player = gui_context_current();
    ItemSelectMenu *e = &item_select_screens[player];
    s32 i;
    s32 one;

    if (is_online_game == 0 && D_0021EDD8 == 1) {
        gui_element_set_image_index(ui_id_offset(&item_select_gui, 0x35), 1);
        e->f1C = asset_cache_request(item_select_local_play_image_asset, -1);
        gui_image_set_source(ui_id_offset(&item_select_gui, 0x35), e->f1C);
        gui_element_set_visible(ui_id_offset(&item_select_gui, 0x35), 1);
    } else {
        gui_element_set_visible(ui_id_offset(&item_select_gui, 0x35), 0);
    }
    for (i = 0, one = 1; i < 8; i++) {
        if (item_select_is_available(i) != 0) {
            gui_element_set_visible(ui_id_offset(&item_select_gui, item_select_icon_widgets[i]), 1);
            if (is_online_game == 0 && D_0021EDD8 == one && i < 4) {
                gui_element_set_color(ui_id_offset(&item_select_gui, item_select_icon_widgets[i]), 0x80404040);
                gui_element_set_image_index(ui_id_offset(&item_select_gui, item_select_icon_widgets[i]), 0x754B);
            } else {
                s32 h;
                if (e->selected_item < 0) {
                    e->selected_item = i;
                }
                gui_element_set_color(ui_id_offset(&item_select_gui, item_select_icon_widgets[i]), 0x80808080);
                h = ui_id_offset(&item_select_gui, item_select_icon_widgets[i]);
                gui_element_set_image_index(h, item_select_get_icon(i));
            }
        } else {
            gui_element_set_visible(ui_id_offset(&item_select_gui, item_select_icon_widgets[i]), 0);
        }
    }
    if (e->selected_item < 0) {
        e->selected_item = 8;
    }
    item_select_update_extra_icons(player);
}
