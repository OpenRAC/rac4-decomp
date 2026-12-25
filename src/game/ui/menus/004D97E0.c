#include "common.h"
#include "names/game.h"
extern u8 D_321650[];
extern s32 D_221B68;
s32 gui_context_current(void);
void func_004D9BF0(void);
void func_004A1140(void *, void *, s32, void *, s32, s32);
s32 ui_id_offset(void *, s32);
void func_0049D170(s32, s32, s32);
void func_0049D280(s32, s32);
void func_0049C248(s32, s32);
void func_004A1170(void *);
/* Builds the current player's 7-entry picture screen: widgets, list and window. */
void func_004D97E0(void) {
    s32 player = gui_context_current();
    u8 *page = D_321650 + player * 0x124;
    u8 *list = page + 0xB4;
    func_004D9BF0();
    *(s32 *)(page + 4) = 0;
    *(s32 *)page = 0;
    func_004A1140(list, page + 0xC, 7, 0, 0, 0);
    func_0049D170(player, 0, ui_id_offset(&D_221B68, 6));
    func_0049D280(player, 1);
    func_0049C248(player, 0);
    func_004A1170(list);
    *(s32 *)(page + 8) = 7;
}
