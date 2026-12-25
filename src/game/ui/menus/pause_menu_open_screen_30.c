#include "common.h"
#include "names/game.h"

/* Stores func_004A0208's result in the 0x1F8-byte slot of D_3098F0 for the current owner, clears D_0021F7E8 and registers the owner with count 0x1E. */
extern void func_00497980(s32 arg0);
extern void func_0049B1A0(s32 param, s32 count);
extern s32 func_004A0208(s32 arg0);
extern s32 gui_context_current(void);
extern s8 D_3098F0[];
s8 D_0021F7E8 = 0;

/* Menu entry: saves the player's list selection for the main page and opens menu screen 30 and
   plays UI sound 7. */
void pause_menu_open_screen_30(void) {
    s32 player = gui_context_current();
    s32 selection = func_004A0208(player);
    D_0021F7E8 = 0;
    *(s32 *)(D_3098F0 + player * 0x1F8) = selection;
    func_0049B1A0(player, 0x1E);
    func_00497980(7);
}
