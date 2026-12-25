#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 _pC[0x10];
    s32 f1C;
    u8 _p20[0x44];
} Type1;

extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004CBB98(s32 id);
extern s32 func_004CC7A0(s32 arg0);
extern s32 func_004CC8A8(s32 arg0);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 func_00506120(u32 id, u32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_003D2738[];
extern s32 D_001CE360[];
extern s32 item_select_gui;
extern Type1 item_select_screens[];

/* Shows the icon of each of the eight item slots that is available, greyed out when the online
   rules disallow it, and selects the first usable one (slot 8 if none). */
void func_004CB938(void) {
    s32 player = gui_context_current();
    Type1 *e = &item_select_screens[player];
    s32 i;
    s32 one;

    if (is_online_game == 0 && D_0021EDD8 == 1) {
        gui_element_set_image_index(ui_id_offset(&item_select_gui, 0x35), 1);
        e->f1C = func_00499CA0(D_001CE360, -1);
        func_00506120(ui_id_offset(&item_select_gui, 0x35), e->f1C);
        gui_element_set_visible(ui_id_offset(&item_select_gui, 0x35), 1);
    } else {
        gui_element_set_visible(ui_id_offset(&item_select_gui, 0x35), 0);
    }
    for (i = 0, one = 1; i < 8; i++) {
        if (func_004CC7A0(i) != 0) {
            gui_element_set_visible(ui_id_offset(&item_select_gui, D_003D2738[i]), 1);
            if (is_online_game == 0 && D_0021EDD8 == one && i < 4) {
                gui_element_set_color(ui_id_offset(&item_select_gui, D_003D2738[i]), 0x80404040);
                gui_element_set_image_index(ui_id_offset(&item_select_gui, D_003D2738[i]), 0x754B);
            } else {
                s32 h;
                if (e->f4 < 0) {
                    e->f4 = i;
                }
                gui_element_set_color(ui_id_offset(&item_select_gui, D_003D2738[i]), 0x80808080);
                h = ui_id_offset(&item_select_gui, D_003D2738[i]);
                gui_element_set_image_index(h, func_004CC8A8(i));
            }
        } else {
            gui_element_set_visible(ui_id_offset(&item_select_gui, D_003D2738[i]), 0);
        }
    }
    if (e->f4 < 0) {
        e->f4 = 8;
    }
    func_004CBB98(player);
}
