#include "common.h"
#include "names/game.h"

extern s32 D_0031D100[];
extern s32 D_00221AD8;
extern u8 D_001CDAF0[];
extern s32 gui_context_current(void);
extern void func_00501638(s32, s32, s32);
extern void func_00505B70(s32, s32);
extern s32 ui_id_offset(const s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 func_00499CA0(s32, s32);
extern void gui_element_set_image_index(s32, s32);
extern void func_00506120(s32, s32);

/* Instantiates layout 0x29 for the current player's results screen, sets its texts and requests
   its picture. */
void func_004D6378(void) {
    s32 *page = (s32 *)(gui_context_current() * 0x528 + (s32)D_0031D100);
    func_00501638((s32)&D_00221AD8, 0x29, -1);
    func_00505B70(0xF, D_00221AD8);
    gui_element_set_text(ui_id_offset(&D_00221AD8, 0xA), text_get(0x2350));
    gui_element_set_text(ui_id_offset(&D_00221AD8, 9), text_get(0x31CE));
    gui_element_set_text(ui_id_offset(&D_00221AD8, 0xB), text_get(0x2F0B));
    page[2] = func_00499CA0((s32)D_001CDAF0, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221AD8, 4), 1);
    func_00506120(ui_id_offset(&D_00221AD8, 4), page[2]);
}
