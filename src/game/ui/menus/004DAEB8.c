#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(char *buf, const char *fmt, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 func_00505B70(s32 index, s32 handle);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern char D_0021FC70[];
extern char D_0021FC80[];
extern s32 D_00221B78;
extern char D_00321B18[];
extern char D_00322F10[];

/* Instantiates layout 0x2D for the skin screen and sets its title, button prompts, scrolling
   description and, in split screen, a player hint. */
void func_004DAEB8(void) {
    s32 id;

    func_00501638(&D_00221B78, 0x2D, -1);
    func_00505B70(0xF, D_00221B78);
    id = ui_id_offset(&D_00221B78, 0x15);
    gui_element_set_text(id, (const char *)text_get(0x139E));
    gui_element_set_text(ui_id_offset(&D_00221B78, 0x13), D_00322F10);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        char *fmt = D_0021FC70;
        s32 a = text_get(0x3468);
        s32 b = text_get(0x234F);
        libc_sprintf(D_00321B18, fmt, a, b, text_get(0x2350));
    } else {
        char *fmt = D_0021FC80;
        s32 b = text_get(0x234F);
        libc_sprintf(D_00321B18, fmt, b, text_get(0x2350));
    }
    gui_element_set_text(ui_id_offset(&D_00221B78, 0x14), D_00321B18);
    gui_element_set_image_index(ui_id_offset(&D_00221B78, 0x11), 0x7546);
    gui_text_box_set_options(ui_id_offset(&D_00221B78, 0x17), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&D_00221B78, 0x17), 1);
    func_00506408(ui_id_offset(&D_00221B78, 0x17), 0xB4, 0xA, 0.00031f);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        id = ui_id_offset(&D_00221B78, 0x18);
        gui_element_set_text(id, (const char *)text_get(0x301A));
        gui_element_set_visible(ui_id_offset(&D_00221B78, 0x18), 1);
    }
}
