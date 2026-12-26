#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct LobbyState {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x47];
    char *x64;
} LobbyState;

typedef struct AddBuddyRequest {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
} AddBuddyRequest;

extern u16 mp_buddies_message_header[];
extern u8 mp_buddies_add_callback[];

char *libc_strcpy(char *, char *);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_3f(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(LobbyState *c, s32 a);
s32 mp_buddies_wait_request(u8 *st);
s32 mp_buddies_request(u8 *st);

/* Sends an add-buddy request for the account id and waits for the reply; on success fetches the
   list again. Returns 0 on timeout or rejection, setting error 0x12 for failures. */
s32 mp_buddies_add(u8 *buddies, s32 account_id) {
    AddBuddyRequest request;
    LobbyState *lobby;
    u8 *net;
    s32 success;
    s32 status;
    char *name;

    lobby = mp_session_pal;
    name = lobby->x64;
    request.x0 = mp_buddies_message_header[0];
    libc_strcpy(request.x15, name);
    request.x28 = account_id;
    buddies[0x14] = 1;
    lobby->x0 = 1;
    lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_3f(&request, mp_buddies_add_callback, 0));
    net = (u8 *)&online_session_state_pal;
    success = 1;
    while (buddies[0x14] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->x10 = 0x12;
            if (lobby->x14 == 0) {
                lobby->x14 = 0x12;
            }
            success = 0;
            break;
        }
        lobby->x1C = 1;
        net_run_wait_update_callback_pal();
        lobby->x1C = 0;
        if (net_request_check_timeout_pal(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->x0 = 0;
    buddies[0x14] = 0;
    if (success != 0) {
        status = *(s32 *)(buddies + 0x18);
        if (status == -0x3DD) {
            success = 0;
        } else if (status == -0x3DC) {
            lobby->x10 = 0x12;
            if (lobby->x14 == 0) {
                lobby->x14 = 0x12;
            }
            success = 0;
        }
        if (success != 0) {
            success = mp_buddies_wait_request(buddies);
            if (success != 0) {
                success = mp_buddies_request(buddies);
            }
        }
    }
    return success;
}
