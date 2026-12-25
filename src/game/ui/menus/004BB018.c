#include "common.h"
#include "names/game.h"
void func_0049C290(s32, s32);
void func_0049C400(s32, s32, s32, s32, s32);
void func_0049D170(s32, s32, s32);
void func_0049D280(s32, s32);
void func_004A0BE8(void *, s32);
void func_004A0BF0(void *, s32, s32);
void func_004A1140(void *, void *, s32, void *, s32, s32);
void func_004A11F0(void *, void *);
s32 ui_id_offset(s32 *, s32);
void func_004BBC50();
s32 gui_context_current();
void gui_group_append_element(s32, s32);
extern s32 D_221820;
typedef struct { s32 f0; s32 f4; s32 f8; u8 fC; } Type1;
extern u8 D_30A6F0[];
extern void func_004BCC40(void);
extern void func_004BCE28(void);
/* Builds the challenge list screen for the current player, creates its scrolling list and
   selector, and sets the record to state 0 with all redraw flags set. */
void func_004BB018(void) {
    s32 page;
    s32 player;
    u8 *menu;
    u8 *list;

    player = gui_context_current();
    menu = (player * 0x534) + D_30A6F0;
    func_004BBC50();
    list = menu + 0x4C8;
    func_004A1140(list, menu + 0x18, 0x32, func_004BCC40, 0x30, 1);
    gui_group_append_element(D_221820, *(s32 *)(list + 0x2C));
    func_004A11F0(list, &func_004BCE28);
    func_004A0BF0(list, ui_id_offset(&D_221820, 0xE), 1);
    func_004A0BE8(list, 1);
    func_0049D170(player, 0, ui_id_offset(&D_221820, 0xF));
    func_0049D280(player, 1);
    page = D_221820;
    func_0049C400(player, 0, page, ui_id_offset(&D_221820, 0xF), 0);
    func_0049C290(player, 1);
    ((Type1 *)menu)->f0 = 0;
    ((Type1 *)menu)->f4 = 7;
    ((Type1 *)menu)->fC = 0;
    ((Type1 *)menu)->f8 = 0;
}
