#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_7a(u8 *, s32, s32);
extern void net_forward_clan_request_sent_invites_reply(void);
extern u16 mp_clan_request_header[];
extern u8 *mp_session;

/* Starts the request if enabled and reports whether it was accepted. */
s32 mp_clan_request_sent_invites(u8 *state) {
    s32 request[12];
    s32 ok = 1;
    if (state[0x440] != 0) {
        char *name = *(char **)(mp_session + 0x64);
        *(u16 *)request = mp_clan_request_header[0];
        libc_strcpy((char *)request + 0x15, name);
        state[0x448] = 1;
        request[10] = 1;
        request[11] = *(s32 *)(state + 0x454);
        *(s32 *)(state + 0x44C) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_7a((u8 *)request, (s32)net_forward_clan_request_sent_invites_reply, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
