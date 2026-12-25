#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_text(u32, const char *);
extern void gui_element_set_image_index(s32, u16);
extern s32 func_00505B70(s32 index, s32 handle);

extern s32 D_00221B28;
extern s8 D_00320148[];
extern s8 D_0021FC30[];

/* Instantiates layout 0x37 for the 34-entry picture screen and sets its title, prompt and
   picture widget. */
void func_004D8848(void) {
    s32 temp_s0;
    s32 temp_s2;
    s8 *buf;
    s8 *fmt;

    func_00501638(&D_00221B28, 0x37, -1);
    func_00505B70(0xF, D_00221B28);
    temp_s0 = ui_id_offset(&D_00221B28, 3);
    gui_element_set_text(temp_s0, (const char *)text_get(0x31D4));
    buf = D_00320148;
    fmt = D_0021FC30;
    temp_s2 = text_get(0x3265);
    libc_sprintf(buf, fmt, temp_s2, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&D_00221B28, 2), (const char *)buf);
    gui_element_set_image_index(ui_id_offset(&D_00221B28, 4), 1);
}
