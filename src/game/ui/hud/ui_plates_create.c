#include "common.h"
#include "names/game.h"

extern void *gui_resource_buffer_get(void);
extern s32 gui_layout_build_screen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_group_create(u32 key);

/* Initialize UI widget group for slot arg1 and attach it to parent arg0. */
void ui_plates_create(u32 arg0, s32 arg1)
{
    s32 i;

    gui_group_create((arg1 << 6) + 0x120001);
    for (i = 0; i < 1; i++) {
        gui_layout_build_screen((s32)gui_resource_buffer_get(), 0, 2, 1, 0, (arg1 << 6) + (i << 5) + 0x120002);
        gui_group_append_element((arg1 << 6) + 0x120001, (arg1 << 6) + (i << 5) + 0x120002);
        gui_element_set_visible((arg1 << 6) + (i << 5) + 0x120002, 0);
        gui_element_set_visible((arg1 << 6) + (i << 5) + 0x120004, 0);
    }
    gui_group_append_element(arg0, (arg1 << 6) + 0x120001);
}
