#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 mp_session;
extern u16 D_002218E0[];
extern u8 D_172160[];
extern u8 func_00161270(void);
extern s32 func_00161310(s32 a0);
extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015D470(void);
extern s32 net_send_request_1_05(u8 *obj, s32 arg1, s32 arg2);
extern void func_L00_00773B18(void *arg0);
extern s32 net_request_check_timeout(void *, s32);
extern s32 func_L00_0077A178(void *);

/* Closes the lobby session and waits for the reply, optionally resetting the lobby. Returns 0
   and records menu error 7 or 0x56 on failure. */
s32 func_L00_00779598(u8 *session, s32 reset_lobby) {
    u8 request[0x30];
    u8 *lobby;
    u8 *net;
    s32 success;
    s32 one;

    lobby = (u8 *)mp_session;
    if (func_00161270() != 0) {
        if (func_00161310(1) != 0) {
            *(s32 *)(lobby + 0x10) = 7;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 7;
            }
            return 0;
        }
    }
    *(u16 *)request = D_002218E0[0];
    libc_strcpy((char *)(request + 0x15), *(char **)(lobby + 0x64));
    session[0x154] = 1;
    lobby[0] = 1;
    success = 1;
    one = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_05(request, (s32)func_0015D470, 0));
    net = D_172160;
    for (;;) {
        if (session[0x154] == 0) {
            break;
        }
        if ((net_get_last_result() != 0) || (*(s32 *)(net + 0x2C4) != 0)) {
            *(s32 *)(lobby + 0x10) = 0x56;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x56;
            }
            success = 0;
            break;
        }
        lobby[0x1C] = one;
        func_0015A050();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby[0] = 0;
    session[0x154] = 0;
    if ((success != 0) && (*(s32 *)(session + 0x170) < 0)) {
        *(s32 *)(lobby + 0x10) = 0x56;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 0x56;
        }
        success = 0;
    }
    if (session[0x11E] != 0) {
        success = (func_L00_0077A178(session) == 0) ? 0 : success;
    }
    if (reset_lobby != 0) {
        func_L00_00773B18(lobby);
    }
    return success;
}
