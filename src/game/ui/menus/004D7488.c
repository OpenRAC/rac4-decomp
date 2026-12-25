#include "common.h"
#include "names/game.h"
extern void func_0049C290(s32, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049D170(s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_004A0BE8(void *, s32);
extern void func_004A0BF0(void *, s32, s32);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void func_004D7998(void);
extern s32 gui_context_current(void);
extern void gui_group_append_element(s32, s32);
extern void func_004D7840(void);
extern s32 D_221B08;
extern u8 D_31E898[];
/* Builds the leaderboard screen of the current player: the widgets, the list with its row
   callback and the window rectangles. */
void func_004D7488(void) {
    s32 gui;
    s32 player = gui_context_current();
    u8 *page = player * 0x528 + D_31E898;
    u8 *list;
    func_004D7998();
    list = page + 0x4BC;
    func_004A1140(list, page + 0xC, 0x32, func_004D7840, 0x36, 1);
    gui_group_append_element(D_221B08, *(s32 *)(list + 0x2C));
    func_004A0BF0(list, ui_id_offset(&D_221B08, 1), 1);
    func_004A0BE8(list, 1);
    func_0049D170(player, 0, ui_id_offset(&D_221B08, 7));
    func_0049D280(player, 1);
    gui = D_221B08;
    func_0049C400(player, 0, gui, ui_id_offset(&D_221B08, 7), 0);
    func_0049C290(player, 1);
    *(s32 *)page = 0;
    *(s32 *)(page + 4) = 7;
}
