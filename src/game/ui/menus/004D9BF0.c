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

extern s32 D_00221B68;
extern s8 D_00321620[];
extern s8 D_0021FC60[];

/* Instantiates layout 0x37 for the 7-entry picture screen and sets its title, prompt and picture
   widget. */
void func_004D9BF0(void) {
    s32 title_widget;
    s32 prompt_text;
    s8 *buf;
    s8 *format;

    func_00501638(&D_00221B68, 0x37, -1);
    func_00505B70(0xF, D_00221B68);
    title_widget = ui_id_offset(&D_00221B68, 3);
    gui_element_set_text(title_widget, (const char *)text_get(0x31D5));
    buf = D_00321620;
    format = D_0021FC60;
    prompt_text = text_get(0x3265);
    libc_sprintf(buf, format, prompt_text, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&D_00221B68, 2), buf);
    gui_element_set_image_index(ui_id_offset(&D_00221B68, 4), 1);
}
