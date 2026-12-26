#include "common.h"
#include "names/game.h"
extern s32 gui_context_current(void);
extern void ui_menu_push_page(s32, s32);
extern u8 D_0021F8E8, D_0021F93A, D_0021F938;
/* Set the three entry flags and select the operation for the current slot. */
void challenge_menu_open_screen_21(void)
{
    s32 slot = gui_context_current();
    D_0021F93A = 1;
    D_0021F938 = 1;
    D_0021F8E8 = 1;
    ui_menu_push_page(slot, 21);
}
