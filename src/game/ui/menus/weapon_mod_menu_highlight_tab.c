#include "common.h"
#include "names/game.h"
typedef struct {
    char pad[0x10];
    s32 f10;
    char tail[0x74 - 0x14];
} State;
typedef struct {
    s32 first, second;
} Resource;
extern State D_30B7F8[];
extern Resource D_003D2340[];
extern s32 D_221880;
extern s32 gui_context_current(void), ui_id_offset(s32 *, s32);
extern s32 gui_element_set_color(s32, u32);
extern void func_0049C158(s32, s32, s32, s32);
/* Gives the current tab's widget the highlight color and attaches the second cursor to it. */
void weapon_mod_menu_highlight_tab(void)
{
    s32 tab = D_30B7F8[gui_context_current()].f10;
    s32 context;
    gui_element_set_color(ui_id_offset(&D_221880, D_003D2340[tab].first), 0x80D0D0D0);
    context = gui_context_current();
    func_0049C158(context, 1, ui_id_offset(&D_221880, D_003D2340[tab].second), 0);
}
