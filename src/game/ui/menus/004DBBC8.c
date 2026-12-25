#include "common.h"
#include "names/game.h"

extern void func_0049C248(s32, s32);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32, s32);
extern void func_004A1140(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_004A1170(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004DBEC0(void);
extern s32 gui_context_current(void);

extern s32 D_221B88;
extern u8 D_322FC8[];

/* Builds the current player's model viewer screen: widgets, 9-row list, spin step and window. */
void func_004DBBC8(void) {
    s32 player;
    u8 *page;
    u8 *list;

    player = gui_context_current();
    page = D_322FC8 + player * 0x168;
    func_004DBEC0();
    list = page + 0xE4;
    *(s32 *)page = 0;
    func_004A1140(list, page + 0xC, 9, 0, 0, 0);
    *(f32 *)(page + 0x160) = 0.024543693f;
    func_0049C248(player, 0);
    func_0049D170(player, 0, ui_id_offset(&D_221B88, 0x12));
    func_0049D280(player, 1);
    func_004A1170(list);
    *(s32 *)(page + 4) = 7;
}
