#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void *mp_session;
extern Type4 online_session_state;

typedef struct MpAccountInfoLobby {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x17];
    s32 *account;
    u8 pad38[0x2C];
    char *connection;
} MpAccountInfoLobby;

typedef struct MpAccountInfoRequest {
    u8 message_id[0x15];
    char session_key[0x13];
    s32 account_id;
    u8 pad2C[4];
} MpAccountInfoRequest;

extern char mp_player_lookup_id_format[];
extern u8 mp_account_info_lookup_reply[];
extern s32 D_0021DA64;
extern s32 D_0021DA68;
extern u8 D_0021DA6C;

extern s32 libc_sprintf(char *, const char *, ...);
char *libc_strcpy(void *, void *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_31(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback(void);
s32 net_request_check_timeout(MpAccountInfoLobby *c, s32 a);

/* Requests account information for account id and waits. Returns the reply block, or 0 on
   failure; for the local account it also unscrambles three values from the reply into globals. */
u8 *mp_player_lookup_account_info(u8 *lookup, s32 account_id) {
    MpAccountInfoRequest request;
    MpAccountInfoLobby *lobby;
    char *name;
    u8 *g;
    u8 *info;
    u8 *p;
    u8 *result;
    s32 ok;
    s32 status;
    s32 error;
    s32 crc;
    s32 poly;
    s32 i;

    lobby = mp_session;
    name = lobby->connection;
    libc_sprintf((char *)request.message_id, mp_player_lookup_id_format, 0);
    libc_strcpy(request.session_key, name);
    request.account_id = account_id;
    lookup[0] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_31(&request, mp_account_info_lookup_reply, 0));
    g = (u8 *)&online_session_state;
    ok = 1;
    while (lookup[0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x46;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x46;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    lookup[0] = 0;
    result = 0;
    if (ok != 0) {
        poly = 0xF12477CD;
        status = *(s32 *)(lookup + 0x1C);
        if (status == -0x3DD) {
            error = 0x45;
        } else if (status == 0) {
            goto skip;
        } else {
            error = 0x46;
        }
        lobby->error = error;
        if (lobby->first_error == 0) {
            lobby->first_error = error;
        }
        ok = 0;
    }
skip:
    if (ok != 0) {
        result = lookup + 4;
        if (*lobby->account == account_id) {
            info = lookup + 0x4C;
            crc = -1;
            poly = ~poly << 4;
            for (p = info; p < info + 0x28; p++) {
                crc ^= *p;
                for (i = 7; i >= 0; i--) {
                    if (crc & 1) {
                        crc = (crc >> 1) ^ poly;
                    } else {
                        crc >>= 1;
                    }
                }
            }
            crc ^= 0x1725DFAD;
            D_0021DA64 = *(s32 *)(info + 0x28) ^ (crc & 0xFFFF);
            D_0021DA68 = *(s32 *)(info + 0x2C) ^ ((u32)crc >> 16);
            D_0021DA6C = (info[0x30] ^ (crc & 0xFF)) == 0;
        }
    }
    return result;
}
