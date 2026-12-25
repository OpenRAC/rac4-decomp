#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern u16 D_002218E0[];
extern u8 D_172160[];
extern void libc_memset(void *, s32, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015D4E8();
extern void func_0015D4C0();
extern s32 func_1ED7D30(void *, void *, void *, s32, s32);
extern s32 net_request_check_timeout(void *, s32);

/* Requests a list from the server into the caller's array and waits until it ends. Returns the
   number of records received. */
s32 func_L00_0077A350(u8 *session, s32 entries, s32 capacity) {
    u8 *lobby = (u8 *)mp_session;
    s32 request[9];
    u8 *net;

    libc_memset(request, 0, 0x24);
    *(u16 *)request = D_002218E0[0];
    request[6] = 0x33C;
    *(s32 *)(session + 0x180) = entries;
    *(s32 *)(session + 0x178) = capacity;
    request[7] = 1;
    request[8] = 1;
    session[0x176] = 1;
    *(s32 *)(session + 0x17C) = 0;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_1ED7D30(request, func_0015D4E8, func_0015D4C0, 0, 0));
    net = D_172160;
    while (session[0x176] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x65;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x65;
            }
            break;
        }
        lobby[0x1C] = 1;
        func_0015A050();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            break;
        }
    }
    lobby[0] = 0;
    session[0x176] = 0;
    return *(s32 *)(session + 0x17C);
}
