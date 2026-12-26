#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/l00_request_header.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct Ctx {
    u8 x0;
    u8 pad1[0x7];
    s32 x8;
    u8 padC[0x4];
    s32 x10;
    s32 x14;
    u8 pad18[0x4C];
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    u8 pad2C[0x4];
} Req;

extern s32 D_00172304[];
extern char *libc_strcpy(char *, char *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void net_forward_game_info_refresh_reply(void);
extern s32 net_send_request_4_35(void *, void *, s32);
extern void net_set_last_result_pal(s32);
extern s32 net_get_last_result(void);

// menu request
s32 mp_game_request_info_refresh(u8 *st) {
    Req req;
    Ctx *c;
    s32 ok;

    req.x0 = mp_game_request_header[0];
    ok = 1;
    c = mp_session_pal;
    libc_strcpy(req.x15, c->x64);
    req.x28 = D_00172304[0];
    st[4] = 1;
    *(s32 *)(st + 0xC) = func_0012FEB0(timer_get_ticks(), 0x24000);
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_4_35(&req, net_forward_game_info_refresh_reply, 0));
    if (net_get_last_result() != 0) {
        c->x10 = 0x38;
        if (c->x14 == 0) {
            c->x14 = 0x38;
        }
        ok = 0;
    }
    c->x0 = 0;
    return ok;
}
