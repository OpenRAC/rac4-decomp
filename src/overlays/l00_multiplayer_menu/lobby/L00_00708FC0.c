#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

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
extern u8 D_00172434[];
extern s32 func_L00_0076F280(void *);
extern void func_L00_00708CF0(void);
extern s32 func_L00_00765A40(s32 *);
extern void func_L00_00708980(void);
extern void mp_web_manager_destroy(Menu *);
extern void func_L00_00774A98(Session *);
extern s32 ez_net_ctl_get_status(void *, void *, s32);
extern s32 func_L00_00733B68(void *);
extern s32 func_L00_00708218(s32);
extern s32 func_L00_00733BA8(void *);
extern void func_0015A050(void);
extern void func_L00_007092B0(void);
extern void func_L00_0070A5F8();
extern void func_L00_0070D440(void);
extern void func_L00_00773B18(Session *);

/* Logs out of the lobby: tears the session down and pumps the network until the connection state settles. */
void func_L00_00708FC0(void) {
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
    func_L00_0076F280(connection);
    if (~*account != 0) {
        if (profile[0x11E] != 0) {
            func_L00_00708CF0();
        } else {
            func_L00_00765A40(account);
        }
    }
    if (profile[0x11E] != 0) {
        func_L00_00708980();
    }
    if (D_00172434[0] != 0) {
        mp_web_manager_destroy(menu);
        func_L00_00774A98(session);
    }
    ez_net_ctl_get_status(&status, message, 0x100);
    if (status.state != 5 && status.state != 0) {
        timer = menu->timer;
        func_L00_00733B68(timer);
        ez_net_ctl_get_status(&status, message, 0x100);
        previous = func_L00_00708218(0);
        while ((status.state != 5 && status.state != 0) || func_L00_00733BA8(timer) > 60000) {
            func_0015A050();
            ez_net_ctl_get_status(&status, message, 0x100);
        }
        func_L00_00708218(previous);
    }
    func_L00_007092B0();
    func_L00_0070A5F8();
    func_L00_0070D440();
    func_L00_00773B18(mp_session);
    menu->idle = 0;
}
