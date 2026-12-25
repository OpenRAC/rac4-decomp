#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 picture_list_gui;
extern s32 func_00506BB8(void);
extern s32 func_005026A8(s32 *, s32, s32);
extern s32 func_00506C08(s32, s32);
extern s32 func_004984A0(s32);
extern void func_005027A0(s32 *, s32, f32);
extern s32 func_004A2798(s32 *, s32);
extern char *func_0045E850(s32);
extern s32 func_005062D0(s32, const char *);
extern s32 gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 func_005074A0(s32, s32, s32, f32);

/* Creates the widget group of the current player's picture list, sets its heading texts and
   starts the scrolling on the text widget. */
void func_004D2E08(void)
{
    s32 index = func_00506BB8();
    s32 handle;

    func_005026A8(&picture_list_gui, 0x33, -1);
    func_00506C08(0xF, picture_list_gui);
    func_005027A0(&picture_list_gui, -1, (f32)func_004984A0(index));
    handle = func_004A2798(&picture_list_gui, 0xE);
    func_005062D0(handle, func_0045E850(0x2350));
    handle = func_004A2798(&picture_list_gui, 0xF);
    func_005062D0(handle, func_0045E850(0x2387));
    gui_text_box_set_options(func_004A2798(&picture_list_gui, 0x10), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(func_004A2798(&picture_list_gui, 0x10), 1);
    func_005074A0(func_004A2798(&picture_list_gui, 0x10), 0xB4, 10, 0.00031f);
}
