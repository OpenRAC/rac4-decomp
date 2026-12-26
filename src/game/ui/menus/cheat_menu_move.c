#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void ui_list_select_next(void *arg0);
extern void ui_list_select_previous(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern u8 cheat_menu_entries[];
extern s32 cheat_menu_widgets_short;
extern u8 cheat_menu_screens_short[];

/* Moves the cheat menu selection when it has at least two rows, shows the new row's title (a
   locked text if locked), plays the move sound and marks dirty bits 2 and 4. */
void cheat_menu_move(s32 forward) {
    u8 *rec;
    u8 *q;
    u8 *p;
    u8 *e;
    s32 label;

    rec = cheat_menu_screens_short + gui_context_current() * 0x1A4;
    q = rec + 0x138;
    if (*(s32 *)(q + 0x50) >= 2) {
        if (forward != 0) {
            ui_list_select_previous(q);
        } else {
            ui_list_select_next(q);
        }
        p = rec + 0x138;
        e = cheat_menu_entries + *(s32 *)(p + 0x54) * 0x78;
        if (e[4] == 0) {
            label = ui_id_offset(&cheat_menu_widgets_short, 0xF);
            gui_element_set_text(label, text_get(*(s32 *)(cheat_menu_entries + *(s32 *)(p + 0x54) * 0x78 + 0x10)));
        } else {
            label = ui_id_offset(&cheat_menu_widgets_short, 0xF);
            gui_element_set_text(label, text_get(0x16F));
        }
        sound_play_by_index(0, 0, 0);
        sound_update();
        *(s32 *)(rec + 8) |= 6;
    }
}
