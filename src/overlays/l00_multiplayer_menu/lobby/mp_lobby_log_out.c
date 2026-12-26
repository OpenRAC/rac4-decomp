#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0xC];
} Status;

typedef struct {
    u8 pad0[0x9C];
    void *timer;
    u8 padA0[0x114 - 0xA0];
    u8 idle;
} Menu;

typedef struct {
    u8 pad0[0x34];
    s32 *account;
    u8 pad38[0x10];
    u8 *connection;
    u8 pad4C[0x18];
    u8 *profile;
} Session;

extern Session *mp_session;
extern Menu *mp_menu_manager;
extern u8 mp_lobby_started[];
extern s32 mp_game_leave(void *);
extern void mp_account_sign_out(void);
extern s32 mp_account_logout_checked(s32 *);
extern void mp_session_close_current(void);
extern void mp_web_manager_destroy(Menu *);
extern void mp_lobby_stop(Session *);
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern s32 mp_net_timer_start(void *);
extern s32 mp_menu_set_wait_net_update(s32);
extern s32 mp_net_timer_elapsed(void *);
extern void net_run_wait_update_callback(void);
extern void mp_message_lists_reset(void);
extern void func_L00_0070A5F8();
extern void mp_lobby_state_clear(void);
extern void mp_lobby_reset(Session *);

/* Logs out of the lobby: tears the session down and pumps the network until the connection state settles. */
void mp_lobby_log_out(void) {
    u8 *connection;
    Status status;
    char message[0x100];
    Session *session;
    Menu *menu;
    s32 *account;
    u8 *profile;
    s32 previous;
    void *timer;

    session = mp_session;
    menu = mp_menu_manager;
    account = session->account;
    profile = session->profile;
    connection = session->connection;
    menu->idle = 1;
    mp_game_leave(connection);
    if (~*account != 0) {
        if (profile[0x11E] != 0) {
            mp_account_sign_out();
        } else {
            mp_account_logout_checked(account);
        }
    }
    if (profile[0x11E] != 0) {
        mp_session_close_current();
    }
    if (mp_lobby_started[0] != 0) {
        mp_web_manager_destroy(menu);
        mp_lobby_stop(session);
    }
    ez_net_ctl_get_status(&status, message, 0x100);
    if (status.state != 5 && status.state != 0) {
        timer = menu->timer;
        mp_net_timer_start(timer);
        ez_net_ctl_get_status(&status, message, 0x100);
        previous = mp_menu_set_wait_net_update(0);
        while ((status.state != 5 && status.state != 0) || mp_net_timer_elapsed(timer) > 60000) {
            net_run_wait_update_callback();
            ez_net_ctl_get_status(&status, message, 0x100);
        }
        mp_menu_set_wait_net_update(previous);
    }
    mp_message_lists_reset();
    func_L00_0070A5F8();
    mp_lobby_state_clear();
    mp_lobby_reset(mp_session);
    menu->idle = 0;
}
