#include "common.h"
#include "names/game.h"
/* The UI ID construction follows src/game/ui/hud/ui_plates_create.c. */

extern s32 gui_group_create(u32);
extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_page_add_element(u32);
extern s32 gui_group_append_element(u32, s32);
extern s32 gui_page_add_frame(u32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_image_index(u32, s32);
extern s32 gui_element_set_size(u32, f32, f32);

/* Creates the GUI elements of a context's four boxes under a root and adds the root to parent. */
void ui_boxes_create(u32 parent, s32 context) {
    s32 i;
    gui_group_create((context << 6) + 0x100001);
    for (i=0; i<4; i++) {
        gui_group_create((context << 6) + (0x100002 + (i << 3)));
        gui_element_set_visible((context << 6) + (0x100002 + (i << 3)), 0);
        gui_page_add_element((context << 6) + (0x100003 + (i << 3)));
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100003 + (i << 3)));
        gui_page_add_frame((context << 6) + (0x100004 + (i << 3)));
        gui_element_set_shadow_offset((context << 6) + (0x100004 + (i << 3)), 0.0040000001900f, 0.0053333202377f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100004 + (i << 3)));
        gui_page_add_element((context << 6) + (0x100005 + (i << 3)));
        gui_element_set_image_index((context << 6) + (0x100005 + (i << 3)), 0x7536);
        gui_element_set_size((context << 6) + (0x100005 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100005 + (i << 3)));
        gui_page_add_element((context << 6) + (0x100006 + (i << 3)));
        gui_element_set_image_index((context << 6) + (0x100006 + (i << 3)), 0x7537);
        gui_element_set_size((context << 6) + (0x100006 + (i << 3)), 0.0099999997765f, 0.013333300129f);
        gui_group_append_element((context << 6) + (0x100002 + (i << 3)), (context << 6) + (0x100006 + (i << 3)));
        gui_group_append_element((context << 6) + 0x100001, (context << 6) + (0x100002 + (i << 3)));
    }
    gui_group_append_element(parent, (context << 6) + 0x100001);
}
