#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u16 mp_player_lookup_message_header[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_39(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 net_request_check_timeout(u8 *obj, s32 arg1);
extern void net_forward_player_lookup_find_by_id_reply();

/* Looks up a player by name and waits for the reply. Returns the result block at +0x150, or NULL
   after recording error 0x47 or 0x48. */
void *mp_player_lookup_find_by_name(u8 *lookup, s32 player_name) {
    u8 request[0x50];
    u8 *lobby;
    u8 *tbl;
    void *name;
    s32 ok;
    s32 one;
    s32 flag;
    s32 status;
    void *result;

    one = 1;
    lobby = (u8 *)mp_session;
    name = *(void **)(lobby + 0x64);
    *(u16 *)request = mp_player_lookup_message_header[0];
    libc_strcpy(request + 0x15, name);
    *(s32 *)(request + 0x28) = one;
    text_to_utf8_n_mp((s32)(request + 0x30), player_name, 0x20);
    lookup[0x14C] = one;
    lobby[0] = one;
    ok = 1;
    flag = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_39(request, (s32)net_forward_player_lookup_find_by_id_reply, 0));
    tbl = online_session_state_short;
    while (lookup[0x14C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x48;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x48;
            }
            ok = 0;
            break;
        }
        lobby[0x1C] = flag;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby[0] = 0;
    result = 0;
    lookup[0x14C] = 0;
    if (ok != 0) {
        status = *(s32 *)(lookup + 0x168);
        if (status == -0x3DD) {
            *(s32 *)(lobby + 0x10) = 0x47;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x47;
            }
            ok = 0;
        } else if (status != 0) {
            *(s32 *)(lobby + 0x10) = 0x48;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x48;
            }
            ok = 0;
        }
        result = (ok == 0) ? 0 : (void *)(lookup + 0x150);
    }
    return result;
}
