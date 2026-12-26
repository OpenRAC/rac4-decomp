#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_menu_play_sound(s32 identifier);

/* Pick a menu mode from the profile word at +0x3C and store it on the context. */
s32 mp_clan_invite_screen_check_forced_exit(void *menu) {
    s32 *profile = *(s32 **)((u8 *)mp_session_pal + 0x3C);

    if (*profile == -1) {
        mp_menu_play_sound(0x3D);
        *(s32 *)((u8 *)mp_menu_manager + 0x118) = 7;
        return 1;
    }
    if (*((u8 *)profile + 0x30) != 0) {
        return 0;
    }
    mp_menu_play_sound(0x3D);
    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 5;
    return 1;
}
