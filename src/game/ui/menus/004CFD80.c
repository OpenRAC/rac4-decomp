#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern s32 func_00497848(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 owner, f32 value);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern void gui_text_box_set_options(s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);
extern s32 help_log_gui;

/* Creates the widget group of the current player's help log, sets its heading texts and starts
   the scrolling on the message widget. */
void func_004CFD80(void) {
    s32 player = gui_context_current();
    func_00501638(&help_log_gui, 0x23, -1);
    func_00505B70(0xF, help_log_gui);
    func_00501730(&help_log_gui, -1, (f32)func_00497848(player));
    gui_element_set_text(ui_id_offset(&help_log_gui, 0xB), (const char *)text_get(0x2350));
    gui_element_set_text(ui_id_offset(&help_log_gui, 0xC), (const char *)text_get(0x237D));
    gui_text_box_set_options(ui_id_offset(&help_log_gui, 0xD), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&help_log_gui, 0xD), 1);
    func_00506408(ui_id_offset(&help_log_gui, 0xD), 0xB4, 0xA, 0.00031f);
}
