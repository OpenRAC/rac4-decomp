/* cflags: -fno-thread-jumps */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
} Ctx;

typedef struct Bytes64 {
    u8 b[0x40];
} Bytes64;

typedef struct Req {
    u8 pad0[0x38];
    Bytes64 x38;
    u8 pad78[0x10C - 0x78];
    s32 x10C;
    void *x110;
    s32 x114;
    s32 x118;
    u8 pad11C[4];
} Req;

char *libc_strcpy(void *, void *);
void *libc_memset(void *, s32, s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
void net_connect_params_init(void *, s32, void *, s32, s32);
void func_01EE325C(void *);
s32 net_connect(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
void func_L00_0077F1A0(u8 *);
void func_L00_0077F1B0();

/* Connects to the server whose address is at +0x11 of the session and port at +0x94, trying up
   to four times. Returns 0 and records menu error 0x5A if it does not connect. */
s32 func_L00_0077EF00(u8 *session, char *address, s32 port)
{
    Req params;
    Bytes64 key;
    s32 out[4];
    Ctx *lobby;
    u8 *net;
    s32 success;
    s32 tries;

    if (address != 0) {
        libc_strcpy(session + 0x11, address);
    }
    if (port != -1) {
        *(s32 *)(session + 0x94) = port;
    }
    lobby = D_002234A4;
    net_connect_params_init(&params, 0, session + 0x11, *(s32 *)(session + 0x94), 1);
    params.x10C = 0xFF;
    params.x110 = func_L00_0077F1B0;
    params.x114 = 0;
    params.x118 = 0;
    if (session[0x11C] != 0) {
        func_01EE325C(&key);
    } else {
        libc_memset(&key, 0, 0x40);
    }
    session[0x120] = 0;
    params.x38 = key;
    net = (u8 *)&D_001721E0;
    success = 1;
    tries = 1;
    do {
        lobby->x1C = 1;
        func_0015A080();
        lobby->x1C = 0;
        session[0x11F] = 1;
        func_0015B558(net_connect(&params, out, 0));
        lobby->x0 = 1;
        lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
        while (session[0x11F] != 0) {
            if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
                lobby->x10 = 0x5A;
                if (lobby->x14 == 0) {
                    lobby->x14 = 0x5A;
                }
                success = 0;
                break;
            }
            lobby->x1C = 1;
            func_0015A080();
            lobby->x1C = 0;
            if (session[0x11F] == 0) {
                goto out;
            }
            if (func_L00_00779A28(lobby, 1) == 0) {
                success = 0;
                goto out;
            }
        }
    out:
        lobby->x0 = 0;
        session[0x11F] = 0;
    } while (tries++ < 4 && session[0x120] == 0 && success != 0);
    if (session[0x120] != 0) {
        lobby->x10 = 0;
        lobby->x14 = 0;
        func_L00_0077F1A0(session);
        success = 1;
    } else {
        lobby->x10 = 0x5A;
        if (lobby->x14 == 0) {
            lobby->x14 = 0x5A;
        }
        success = 0;
    }
    return success;
}
