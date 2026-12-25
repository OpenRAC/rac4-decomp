#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 D_002218D8;
extern s8 D_0030D158[];
extern s8 D_0021FA20[];
extern s8 D_0030E500[];
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 func_00505B70(s32 index, s32 handle);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);

/* Creates the shop screen's widget group and sets its title, button prompt and scrolling
   description text. */
void func_004C9340(void)
{
    s32 other;
    s32 resource;
    s32 text;
    s32 label;
    s8 *format;
    s8 *buffer;

    func_00501638(&D_002218D8, 0x2B, -1);
    func_00505B70(0xF, D_002218D8);
    resource = ui_id_offset(&D_002218D8, 0x15);
    text = text_get(0x2F2A);
    gui_element_set_text(resource, (const char *)text);
    other = ui_id_offset(&D_002218D8, 0x13);
    gui_element_set_text(other, (const char *)D_0030E500);
    buffer = D_0030D158;
    format = D_0021FA20;
    label = text_get(0x234F);
    libc_sprintf(buffer, format, label, text_get(0x2350));
    other = ui_id_offset(&D_002218D8, 0x14);
    gui_element_set_text(other, (const char *)buffer);
    other = ui_id_offset(&D_002218D8, 0x11);
    gui_element_set_image_index(other, 0x7534);
    other = ui_id_offset(&D_002218D8, 0x17);
    gui_text_box_set_options(other, 1, 1, 1, 0, 0, 0, 0, 0);
    other = ui_id_offset(&D_002218D8, 0x17);
    gui_element_set_shadow(other, 1);
    other = ui_id_offset(&D_002218D8, 0x17);
    func_00506408(other, 0xB4, 0xA, 0.00031f);
}
