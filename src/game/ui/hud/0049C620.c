#include "common.h"
#include "names/game.h"
/* The UI ID construction follows src/game/ui/hud/0049E048.c. */

extern s32 func_00506B70(u32);
extern s32 gui_element_set_visible(u32, s32);
extern s32 func_00430E80(u32);
extern s32 gui_group_append_element(u32, s32);
extern s32 func_004A06F8(u32);
extern s32 func_005048B8(s32, f32, f32);
extern s32 gui_element_set_image_index(u32, s32);
extern s32 gui_element_set_size(u32, f32, f32);

/* Creates the GUI elements of a context's four boxes under a root and adds the root to parent. */
void func_0049C620(u32 parent, s32 context) {
    s32 i;
    func_00506B70((context << 6) + 0x100001);
    for (i=0; i<4; i++) {
        func_00506B70((context << 6) + (0x100002 + (i << 3)));
        gui_element_set_visible((context << 6) + (0x100002 + (i << 3)), 0);
        func_00430E80((context << 6) + (0x100003 + (i << 3)));
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100003 + (i << 3)));
        func_004A06F8((context << 6) + (0x100004 + (i << 3)));
        func_005048B8((context << 6) + (0x100004 + (i << 3)), 0.0040000001900f, 0.0053333202377f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100004 + (i << 3)));
        func_00430E80((context << 6) + (0x100005 + (i << 3)));
        gui_element_set_image_index((context << 6) + (0x100005 + (i << 3)), 0x7536);
        gui_element_set_size((context << 6) + (0x100005 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100005 + (i << 3)));
        func_00430E80((context << 6) + (0x100006 + (i << 3)));
        gui_element_set_image_index((context << 6) + (0x100006 + (i << 3)), 0x7537);
        gui_element_set_size((context << 6) + (0x100006 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100006 + (i << 3)));
        gui_group_append_element((context << 6) + 0x100001, (context << 6) + (0x100002 + (i << 3)));
    }
    gui_group_append_element(parent, (context << 6) + 0x100001);
}
