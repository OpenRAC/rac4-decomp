/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *mp_unread_message_icon_set(void *owner);
extern void *mp_unread_message_label_set(void *owner);
extern u8 mp_message_deferred_dispatch_enabled_l00;
extern u8 D_L00_00220AD1;

void game_list_menu_close(PalMultiplayerMenu *menu)
{
    mp_message_deferred_dispatch_enabled_l00 = 0;
    D_L00_00220AD1 = 0;
    mp_unread_message_label_set(NULL);
    mp_unread_message_icon_set(NULL);
    (*(u8 **)((u8 *)mp_session_pal + 0x44))[0x14] = 0;
    mp_screen_close_widgets(menu);
    mp_screen_release_resources((s32)menu);
}
