#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(char *, const char *, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 func_00505B70(s32 index, s32 handle);
extern void gui_text_box_set_options(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);
extern s32 D_002219F8;
extern char D_0021FBC0[];
extern char D_0031B988[];
extern char D_0031CD30[];

/* Builds the widgets of the shop screen: layout 0x2D with its title, button prompts and
   scrolling description box. */
void func_004D5A08(void) {
    s32 id;
    s32 a;
    char *buf;
    char *fmt;

    func_00501638(&D_002219F8, 0x2D, -1);
    func_00505B70(0xF, D_002219F8);
    id = ui_id_offset(&D_002219F8, 0x15);
    gui_element_set_text(id, (const char *)text_get(0x2F2A));
    gui_element_set_text(ui_id_offset(&D_002219F8, 0x13), D_0031CD30);
    buf = D_0031B988;
    fmt = D_0021FBC0;
    a = text_get(0x234F);
    libc_sprintf(buf, fmt, a, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&D_002219F8, 0x14), buf);
    gui_element_set_image_index(ui_id_offset(&D_002219F8, 0x11), 0x7534);
    gui_text_box_set_options(ui_id_offset(&D_002219F8, 0x17), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&D_002219F8, 0x17), 1);
    func_00506408(ui_id_offset(&D_002219F8, 0x17), 0xB4, 0xA, 0.00031f);
}
