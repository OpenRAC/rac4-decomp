#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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
    void *x68;
} Lobby;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    u8 pad2C[0x4];
} Req;

extern u16 D_002218F0[];
extern u8 D_0015D278[];

char *libc_strcpy(void *, void *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_c4(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Lobby *c, s32 a);
s32 func_L00_00776898(u8 *st);
s32 func_L00_00776038(u8 *arg0);

s32 func_L00_007766E8__pal(u8 *st, s32 account_id)
{
    Req request;
    Lobby *lobby;
    u8 *g;
    s32 ok;
    s32 status;
    char *p;

    lobby = D_002234A4;
    p = lobby->x64;
    request.x0 = D_002218F0[0];
    libc_strcpy(request.x15, p);
    request.x28 = account_id;
    st[0x24] = 1;
    lobby->busy = 1;
    lobby->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_c4(&request, D_0015D278, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (st[0x24] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        func_0015A080();
        lobby->in_wait_update = 0;
        if (func_L00_00779A28(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->busy = 0;
    st[0x24] = 0;
    if (ok != 0) {
        status = *(s32 *)(st + 0x28);
        if (status == -0x3DD) {
            ok = 0;
        } else if (status == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
        }
        if (ok != 0) {
            ok = func_L00_00776898(st);
            if (ok != 0) {
                ok = func_L00_00776038(st);
            }
        }
    }
    return ok;
}
