#include "common.h"
#include "names/game.h"
extern u8 D_321140[];
extern s32 D_221B48;
s32 gui_context_current(void);
void func_004D9048(void);
void func_004A1140(void *, void *, s32, void *, s32, s32);
s32 ui_id_offset(void *, s32);
void func_0049D170(s32, s32, s32);
void func_0049D280(s32, s32);
void func_0049C248(s32, s32);
void func_004A1170(void *);
/* Builds the current player's description screen: widgets, 6-row list and window. */
void func_004D8D98(void) {
    s32 player = gui_context_current();
    u8 *page = D_321140 + player * 0x114;
    u8 *list = page + 0xA8;
    func_004D9048();
    *(s32 *)(page + 4) = 0;
    *(s32 *)page = 0;
    func_004A1140(list, page + 0x18, 6, 0, 0, 0);
    func_0049D170(player, 0, ui_id_offset(&D_221B48, 5));
    func_0049D280(player, 1);
    func_0049C248(player, 0);
    func_004A1170(list);
    *(s32 *)(page + 8) = 7;
}
