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
extern void func_004BE3A0(void);
extern s32 gui_context_current(void);
extern void gui_group_append_element(s32, s32);
extern void func_004C10F0(void);
extern s32 D_221860;
extern u8 D_30B358[];
/* Builds the star map screen for the current player: creates the destination list and selector
   and sets the record to state 0 with all redraw flags set. */
void func_004BD5B8(void) {
    s32 page;
    s32 player = gui_context_current();
    u8 *menu = player * 0x258 + D_30B358;
    u8 *list;
    *(f32 *)(menu + 0x10) = 0.9f;
    list = menu + 0x1EC;
    func_004BE3A0();
    func_004A1140(list, menu + 0x24, 0x13, func_004C10F0, 0x32, 1);
    gui_group_append_element(D_221860, *(s32 *)(list + 0x2C));
    func_004A0BF0(list, ui_id_offset(&D_221860, 8), 1);
    func_004A0BE8(list, 1);
    func_0049D170(player, 0, ui_id_offset(&D_221860, 0xC));
    func_0049D280(player, 1);
    page = D_221860;
    func_0049C400(player, 0, page, ui_id_offset(&D_221860, 0xC), 0);
    func_0049C290(player, 1);
    *(s32 *)(menu + 0xC) = 0;
    *(s32 *)(menu + 4) = 7;
    *(u8 *)(menu + 8) = 0;
    *(s32 *)menu = 0;
}
