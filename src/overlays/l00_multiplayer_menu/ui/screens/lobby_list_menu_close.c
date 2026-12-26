/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "vu0.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *mp_session_l00;
extern void mp_game_list_set_compare(s32, s32);
extern void net_leave_game(void);
extern s32 net_disconnect_and_wait(void);
extern void mp_screen_close_widgets(u8 *);
extern void mp_screen_release_resources(u8 *);

/* Runs when the lobby list screen closes: removes the list callback and, unless the player is
   quitting online play or joining an entry, calls two shutdown routines before the base close
   steps. */
void lobby_list_menu_close(u8 *menu) {
    s32 game_list;
    u8 *session;
    s32 session_list;

    session = mp_session_l00;
    if (session != 0) {
        session_list = *(s32 *)(session + 0x44);
        game_list = session_list;
    } else {
        game_list = 0;
    }
    mp_game_list_set_compare(game_list, 0);
    if (*(u8 *)(menu + 0x274) == 0) {
        if (*(u8 *)(menu + 0x112C) == 0) {
            net_leave_game();
            net_disconnect_and_wait();
        }
    }
    mp_screen_close_widgets(menu);
    mp_screen_release_resources(menu);
}
