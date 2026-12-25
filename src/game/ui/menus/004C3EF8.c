#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049C248(s32 a, s32 b);
extern void func_0049C328(s32 arg0, s32 arg1, s32 arg2);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004C33D0(void);
extern void func_004C3988(void);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 D_00221888;
extern u8 weapon_mod_menus[];

/* Leaves a mod list: unhighlights the current mod of the active tab, plays sound 8, returns to
   phase 1 and sets flag bit 7. */
void func_004C3EF8(void) {
    s32 context = gui_context_current();
    u8 *menu = weapon_mod_menus + context * 0x74;
    s32 tab;
    func_0049C328(context, 0, 1);
    func_0049C328(context, 1, 1);
    func_0049C248(context, 2);
    func_0049C248(context, 3);
    tab = *(s32 *)(menu + 0x10);
    switch (tab) {
    case 1:
        func_004C3988();
        gui_element_set_text(ui_id_offset(&D_00221888, 0x51), (const char *)text_get(0x304F));
        break;
    case 2:
        func_004C33D0();
        gui_element_set_text(ui_id_offset(&D_00221888, 0x50), (const char *)text_get(0x304E));
        break;
    }
    func_00497980(8);
    *(s32 *)menu = 1;
    *(s32 *)(menu + 8) |= 0x80;
}
