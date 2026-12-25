#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Ctx {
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
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
} Req;

extern u16 D_002217D0[];
extern u8 online_session_state[];
extern struct Ctx *mp_session;
extern u8 D_0015CC50[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_3f(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
s32 net_request_check_timeout(Ctx *c, s32 a);
s32 func_L00_00766DD0(u8 *st);
s32 mp_buddies_request(u8 *st);

/* Sends an add-buddy request for the account id and waits for the reply; on success fetches the
   list again. Returns 0 on timeout or rejection, setting error 0x12 for failures. */
s32 mp_buddies_add(u8 *buddies, s32 account_id) {
    Req request;
    Ctx *lobby;
    u8 *net;
    s32 success;
    s32 status;
    char *name;

    lobby = mp_session;
    name = lobby->x64;
    request.x0 = D_002217D0[0];
    libc_strcpy(request.x15, name);
    request.x28 = account_id;
    buddies[0x14] = 1;
    lobby->x0 = 1;
    lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_3f(&request, D_0015CC50, 0));
    net = online_session_state;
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
        func_0015A050();
        lobby->x1C = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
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
            success = func_L00_00766DD0(buddies);
            if (success != 0) {
                success = mp_buddies_request(buddies);
            }
        }
    }
    return success;
}
