#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_82(u8 *obj, s32 arg1, s32 arg2);
extern void net_forward_clan_request_challenges_reply(void);
extern u8 *mp_session;
extern u16 mp_clan_request_header[];

/* Requests the clan challenge list when it is enabled, with the list capacity and two filter
   values that are remembered for retries. Returns 0 if the request could not be sent. */
s32 mp_clan_request_challenges(u8 *clan, s32 kind, s32 start) {
    u8 request[0x3C];
    s32 ok = 1;

    if (clan[0x4F8] != 0) {
        char *name = *(char **)(mp_session + 0x64);
        s32 clan_id;
        s32 value;
        s32 capacity;

        *(s32 *)(clan + 0x4F4) = start;
        clan[0x4F0] = kind;
        *(u16 *)request = mp_clan_request_header[0];
        libc_strcpy((char *)request + 0x15, name);

        clan_id = *(s32 *)clan;
        value = *(s32 *)(clan + 0x4F4);
        capacity = *(s32 *)(clan + 0x50C);
        clan[0x500] = 1;
        *(s32 *)(request + 0x28) = clan_id;
        *(s32 *)(request + 0x2C) = 1;
        *(s32 *)(request + 0x30) = capacity;
        *(s32 *)(request + 0x34) = value;
        *(s32 *)(request + 0x38) = kind;
        *(s32 *)(clan + 0x504) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_82(request, (s32)net_forward_clan_request_challenges_reply, 0));
        if (net_get_last_result() != 0) {
            ok = 0;
        }
    }
    return ok;
}
