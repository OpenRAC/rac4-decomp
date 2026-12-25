#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern s32 func_00497848(u32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 arg1, f32 value);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern void gui_text_box_set_options(s32 id, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);

extern s32 picture_list_gui;

/* Creates the widget group of the current player's picture list, sets its heading texts and
   starts the scrolling on the text widget. */
void func_004D1EF8(void)
{
    s32 player = gui_context_current();
    s32 label;

    func_00501638(&picture_list_gui, 0x33, -1);
    func_00505B70(0xF, picture_list_gui);
    func_00501730(&picture_list_gui, -1, (f32)func_00497848(player));
    label = ui_id_offset(&picture_list_gui, 0xE);
    gui_element_set_text(label, (const char *)text_get(0x2350));
    label = ui_id_offset(&picture_list_gui, 0xF);
    gui_element_set_text(label, (const char *)text_get(0x2387));
    gui_text_box_set_options(ui_id_offset(&picture_list_gui, 0x10), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&picture_list_gui, 0x10), 1);
    func_00506408(ui_id_offset(&picture_list_gui, 0x10), 0xB4, 0xA, 0.00031f);
}
