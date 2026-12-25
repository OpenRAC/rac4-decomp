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

typedef struct Lobby {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x47];
    char *x64;
} Lobby;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
} Req;

extern u16 D_00221830[];
extern u8 D_0015D268[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_c4(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
s32 net_request_check_timeout(Lobby *c, s32 a);
s32 func_L00_00771888(u8 *p);
s32 func_L00_00771028(u8 *p);

// Menu request loop (`net_send_request_1_c4`, flag at +0x24, error 0x13): result -0x3DD fails, -0x3DC only
// reports 0x13; on success runs func_L00_00771888 then func_L00_00771028.
s32 func_L00_007716D8(u8 *ignore, s32 account_id) {
    Req request;
    Lobby *lobby;
    u8 *g;
    s32 ok;
    s32 status;
    char *name;

    lobby = mp_session;
    name = lobby->x64;
    request.x0 = D_00221830[0];
    libc_strcpy(request.x15, name);
    request.x28 = account_id;
    ignore[0x24] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_c4(&request, D_0015D268, 0));
    g = (u8 *)&online_session_state;
    ok = 1;
    while (ignore[0x24] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        func_0015A050();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    ignore[0x24] = 0;
    if (ok != 0) {
        status = *(s32 *)(ignore + 0x28);
        if (status == -0x3DD) {
            ok = 0;
        } else if (status == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
        }
        if (ok != 0) {
            ok = func_L00_00771888(ignore);
            if (ok != 0) {
                ok = func_L00_00771028(ignore);
            }
        }
    }
    return ok;
}
