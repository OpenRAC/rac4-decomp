#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 func_00505B70(s32 index, s32 handle);
extern void *func_0054A980(s32 arg0);
extern s32 func_0054AA00(void);
extern void *func_0054AA30(void);
extern s32 func_0054AAD8(s32 arg0);
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 D_221768;

/* Creates the banner layout and sets its texts from the current level: a text chosen by the
   mission on levels 1 and 21, otherwise the current challenge's or mission's names. */
void func_004B57C0(void) {
    s32 mode;
    s32 text_id;
    s32 element;
    s32 var_s1;
    s32 *challenge;
    s32 *mission;

    func_00501638(&D_221768, 0x1A, -1);
    func_00505B70(0xD, D_221768);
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
        element = ui_id_offset(&D_221768, 4);
        text_id = var_s1;
        goto block_12;
    }
    challenge = (s32 *)func_0054A980(func_0054AAD8(current_level));
    if (challenge[4] == func_0054AA00()) {
        element = ui_id_offset(&D_221768, 4);
        text_id = challenge[1];
block_12:
        gui_element_set_text(element, text_get(text_id));
        gui_element_set_visible(ui_id_offset(&D_221768, 0xA), 0);
        return;
    }
    mission = (s32 *)func_0054AA30();
    var_s1 = ui_id_offset(&D_221768, 4);
    gui_element_set_text(var_s1, text_get(mission[2]));
    var_s1 = ui_id_offset(&D_221768, 0xA);
    gui_element_set_text(var_s1, text_get(mission[4]));
    gui_element_set_visible(ui_id_offset(&D_221768, 0xA), 1);
}
