#include "request_status.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct Ctx {
    u8 pad0[0x64];
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s32 x38;
    u8 pad3C[0x4];
} Req;

#include "pal/l00_request_template.h"
extern char *libc_strcpy(char *, char *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void net_forward_clan_request_challenges_reply(void);
extern s32 net_send_request_1_82(void *, void *, s32);

/* Requests the clan challenge list when it is enabled, with the list capacity and two filter
   values that are remembered for retries. Returns 0 if the request could not be sent. */
s32 mp_clan_request_challenges(u8 *obj, s32 mode, s32 start) {
    Req req;
    s32 ok;
    char *name;

    ok = 1;
    if (obj[0x4F8] != 0) {
        name = ((Ctx *)mp_session_pal)->x64;
        *(s32 *)(obj + 0x4F4) = start;
        obj[0x4F0] = mode;
        req.x0 = mp_clan_request_header[0];
        libc_strcpy(req.x15, name);
        req.x28 = *(s32 *)(obj + 0x0);
        req.x2C = ok;
        req.x30 = *(s32 *)(obj + 0x50C);
        req.x34 = *(s32 *)(obj + 0x4F4);
        req.x38 = mode;
        obj[0x500] = ok;
        *(s32 *)(obj + 0x504) = func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_82(&req, net_forward_clan_request_challenges_reply, 0));
        if (net_set_last_result_pal() != 0) {
            ok = 0;
        }
    }
    return ok;
}
