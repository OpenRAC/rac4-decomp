#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char D_0030B358[];
extern s32 star_map_page;
extern s32 func_0045DE00(void);
extern s32 gui_context_current(void);
extern void func_0049C4B0(s32, s32, s32, s32);
extern void func_004C1360(void);
void func_00497EB8(s32 arg0, s32 arg1);
void func_0049B0D8(s32 arg0);
/* Closes the star map screen for the current player, then either calls func_00497EB8 or pops the
   menu, depending on byte +8. */
void func_004BD6F0(void)
{
    char *menu;
    s32 player;
    func_0045DE00();
    player = gui_context_current();
    menu = D_0030B358 + player * 600;
    *(s32 *)(menu + 4) = 0;
    func_0049C4B0(player, 0, star_map_page, 0);
    func_004C1360();
    if (*(u8 *)(menu + 8))
        func_00497EB8(player, 0);
    else
        func_0049B0D8(player);
}
