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
extern s32 net_send_request_1_39(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_player_lookup_message_header[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern void net_forward_player_lookup_find_by_id_reply();

/* Looks up a player by account id and waits for the reply. Returns the result block at +0x150,
   or 0 after recording error 0x47 or 0x48. */
u8 *mp_player_lookup_find_by_id(u8 *lookup, s32 account_id) {
    u8 *lobby = (u8 *)mp_session;
    s32 request[20];
    u8 *tbl;
    char *name = *(char **)(lobby + 0x64);
    s32 ok;
    s32 status;
    s32 error;
    u8 *ret;

    *(u16 *)request = mp_player_lookup_message_header[0];
    libc_strcpy((char *)request + 0x15, name);
    request[11] = account_id;
    request[10] = 0;
    lookup[0x14C] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_39((u8 *)request, (s32)net_forward_player_lookup_find_by_id_reply, 0));
    tbl = online_session_state_short;
    ok = 1;
    while (lookup[0x14C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x48;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x48;
            }
            ok = 0;
            break;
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
    ret = 0;
    lookup[0x14C] = 0;
    if (ok != 0) {
        status = *(s32 *)(lookup + 0x168);
        if (status == -0x3DD) {
            error = 0x47;
        } else if (status != 0) {
            error = 0x48;
        } else {
            goto done;
        }
        *(s32 *)(lobby + 0x10) = error;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = error;
        }
        ok = 0;
    done:
        ret = ok ? lookup + 0x150 : 0;
    }
    return ret;
}
