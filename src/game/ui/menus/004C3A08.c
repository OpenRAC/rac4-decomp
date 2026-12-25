#include "common.h"
#include "names/game.h"
typedef struct Type1 { s32 f0; s32 f4; } Type1;
typedef struct Type2 { u8 pad0[0x22]; s16 f22; } Type2;
extern s32 text_get(s32);
extern void func_0049C158(s32, s32, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_context_current(void);
extern Type2 *func_00549B00(s32);
extern Type1 D_003D2298[];
extern s32 D_221888;
extern u8 D_30B7F8[];
/* Highlights the current omega mod widget, attaches the cursor to it and shows the mod's name,
   or string 0x34B6 for entry 0. */
void func_004C3A08(void) {
    s32 first;
    s32 second;
    s32 context = gui_context_current();
    u8 *menu = context * 0x74 + D_30B7F8;
    func_0049C158(context, 2, ui_id_offset(&D_221888, D_003D2298[*(s32 *)(menu + 0x14)].f4), 0);
    gui_element_set_color(ui_id_offset(&D_221888, D_003D2298[*(s32 *)(menu + 0x14)].f0), 0x80D0D0D0);
    if (*(s32 *)(menu + 0x14) > 0) {
        first = ui_id_offset(&D_221888, 0x51);
        gui_element_set_text(first, text_get(func_00549B00(*(s32 *)(menu + 0x14))->f22));
        return;
    }
    second = ui_id_offset(&D_221888, 0x51);
    gui_element_set_text(second, text_get(0x34B6));
}
