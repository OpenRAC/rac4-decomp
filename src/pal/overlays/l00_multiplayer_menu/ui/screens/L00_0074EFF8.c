/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"

/* Closes the start menu: restores the context byte saved at open and runs the base close. */
void func_L00_0074EFF8(PalMultiplayerMenu *menu)
{
    ((u8 *)mp_menu_manager)[0x114] = ((u8 *)menu)[0x260];
    func_L00_0071F2E0(menu);
    func_L00_0071FCE8((s32)menu);
}
