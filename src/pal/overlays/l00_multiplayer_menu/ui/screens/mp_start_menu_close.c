/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Closes the start menu: restores the context byte saved at open and runs the base close. */
void mp_start_menu_close(PalMultiplayerMenu *menu)
{
    ((u8 *)mp_menu_manager)[0x114] = ((u8 *)menu)[0x260];
    mp_screen_close_widgets(menu);
    mp_screen_release_resources((s32)menu);
}
