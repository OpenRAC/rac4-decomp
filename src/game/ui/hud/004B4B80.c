/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 text_get(s32);
s32 ui_id_offset(s32 *, s32);
s32 func_00501638(s32 *, s32, s32);
s32 gui_element_set_visible(s32, s32);
s32 gui_element_set_text(s32, s32);
s32 gui_element_set_alpha(s32, f32);
s32 func_005055E0(s32, s32);
s32 func_00505B70(s32, s32);
extern s32 D_00221748;

/* Creates the results screen layout in context slot 0xC and sets its fixed texts, hiding the
   reward icon. */
void func_004B4B80(void) {
    s32 subtitle;
    s32 footer;

    func_00501638(&D_00221748, 0x17, -1);
    func_00505B70(0xC, D_00221748);
    func_005055E0(ui_id_offset(&D_00221748, 0xE), 1);
    subtitle = ui_id_offset(&D_00221748, 0x2D);
    gui_element_set_text(subtitle, text_get(0x2F0B));
    footer = ui_id_offset(&D_00221748, 6);
    gui_element_set_text(footer, text_get(0x2F12));
    gui_element_set_visible(ui_id_offset(&D_00221748, 0x35), 1);
    gui_element_set_alpha(ui_id_offset(&D_00221748, 0x35), 0.0f);
}
