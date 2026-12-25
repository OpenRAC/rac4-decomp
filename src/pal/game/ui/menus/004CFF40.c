#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 challenge_menu_gui;
extern s32 func_00506BB8(void);
extern void func_005026A8(s32 *, s32, s32);
extern void func_00506C08(s32, s32);
extern s32 func_004984A0(s32);
extern void func_005027A0(s32 *, s32, f32);
extern s32 func_004A2798(s32 *, s32);
extern const char *func_0045E850(s32);
extern s32 func_005062D0(u32, const char *);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_shadow(s32, s32);
extern void func_005074A0(s32, f32, s32, s32);

/* Creates the widget group of the current player's challenge list, sets its heading texts and
   starts the scrolling on the description widget. */
void func_004CFF40(void) {
    s32 index = func_00506BB8();
    s32 other;

    func_005026A8(&challenge_menu_gui, 0x26, -1);
    func_00506C08(0xF, challenge_menu_gui);
    func_005027A0(&challenge_menu_gui, -1, (f32)func_004984A0(index));
    other = func_004A2798(&challenge_menu_gui, 0xE);
    func_005062D0(other, func_0045E850(0x2350));
    other = func_004A2798(&challenge_menu_gui, 0xF);
    func_005062D0(other, func_0045E850(0x2383));
    other = func_004A2798(&challenge_menu_gui, 0x10);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = func_004A2798(&challenge_menu_gui, 0x10);
    gui_element_set_shadow(other, 1);
    other = func_004A2798(&challenge_menu_gui, 0x10);
    func_005074A0(other, 0.00031f, 0xB4, 0xA);
}
