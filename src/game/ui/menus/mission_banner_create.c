#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern void *challenge_set_get(s32 arg0);
extern s32 challenge_current_id_get(void);
extern void *challenge_current_def_get(void);
extern s32 level_get_challenge_set(s32 arg0);
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 mission_banner_gui_short;

/* Creates the banner layout and sets its texts from the current level: a text chosen by the
   mission on levels 1 and 21, otherwise the current challenge's or mission's names. */
void mission_banner_create(void) {
    s32 mode;
    s32 text_id;
    s32 element;
    s32 var_s1;
    s32 *challenge;
    s32 *mission;

    gui_layout_instantiate(&mission_banner_gui_short, 0x1A, -1);
    gui_set_page_root(0xD, mission_banner_gui_short);
    if (current_level == 1 || current_level == 0x15) {
        mode = current_challenge_index;
        if (mode == 13) {
            var_s1 = 0x363D;
        } else if (mode == 17) {
            var_s1 = 0x363E;
        } else if (mode == 21) {
            var_s1 = 0x363F;
        } else {
            var_s1 = ((mode ^ 0x1C) != 0) ? 0 : 0x3640;
        }
        element = ui_id_offset(&mission_banner_gui_short, 4);
        text_id = var_s1;
        goto block_12;
    }
    challenge = (s32 *)challenge_set_get(level_get_challenge_set(current_level));
    if (challenge[4] == challenge_current_id_get()) {
        element = ui_id_offset(&mission_banner_gui_short, 4);
        text_id = challenge[1];
block_12:
        gui_element_set_text(element, text_get(text_id));
        gui_element_set_visible(ui_id_offset(&mission_banner_gui_short, 0xA), 0);
        return;
    }
    mission = (s32 *)challenge_current_def_get();
    var_s1 = ui_id_offset(&mission_banner_gui_short, 4);
    gui_element_set_text(var_s1, text_get(mission[2]));
    var_s1 = ui_id_offset(&mission_banner_gui_short, 0xA);
    gui_element_set_text(var_s1, text_get(mission[4]));
    gui_element_set_visible(ui_id_offset(&mission_banner_gui_short, 0xA), 1);
}
