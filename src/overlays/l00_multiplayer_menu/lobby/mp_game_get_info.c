#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_35(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void net_forward_game_get_info_reply(void);
extern u16 mp_game_request_header[];
extern s32 mp_session;
extern u8 online_session_state_short[];

/* Requests the information of game arg1 and waits for the reply. Returns the 0x284-byte offset
   block of the game object, or 0 after recording an error. */
u8 *mp_game_get_info(u8 *game, s32 game_id) {
    u8 *lobby = (u8 *)mp_session;
    s32 request[12];
    u8 *tbl;
    s32 ok;
    s32 error;

    game[3] = 0;
    *(u16 *)request = mp_game_request_header[0];
    libc_strcpy((char *)request + 0x15, *(char **)(lobby + 0x64));
    request[10] = game_id;
    game[0x10] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_35((u8 *)request, (s32)net_forward_game_get_info_reply, 0));
    tbl = online_session_state_short;
    ok = 1;
    while (game[0x10] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x38;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x38;
            }
            ok = 0;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby[0] = 0;
    game[0x10] = 0;
    if (ok != 0) {
        error = *(s32 *)(game + 0x29C);
        if (error == -0x3DF || error == -0x3D1) {
            error = 0x3F;
        } else if (error != 0) {
            error = 0x38;
        } else {
            goto done;
        }
        *(s32 *)(lobby + 0x10) = error;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = error;
        }
        ok = 0;
    }
done:
    return ok ? game + 0x284 : 0;
}
