#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

typedef struct Req {
    u16 x0;
    u8 pad2[0x16];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
} Req;

extern u16 D_00221970[];
extern u8 D_0015D430[];

s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_4_12(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Sends a channel list filter (enable flag and four fields) and waits for the answer. Returns 0
   and records menu error 0x50 on failure, timeout or a refused status. */
s32 mp_channel_set_filter(u8 *channels, s32 flag, s32 field1, s32 field2, s32 field3, s32 field4) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;

    r.x0 = D_00221970[0];
    r.x18 = field1;
    r.x1C = field2;
    r.x20 = field3;
    r.x24 = field4;
    c = mp_session_pal;
    if (flag != 0) {
        r.x28 = 1;
    } else {
        r.x28 = 0;
    }
    r.x2C = 0x20;
    channels[0xE4] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_4_12(&r, D_0015D430, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (channels[0xE4] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x50;
            if (c->x14 == 0) {
                c->x14 = 0x50;
            }
            ok = 0;
            break;
        }
        c->x1C = 1;
        net_run_wait_update_callback_pal();
        c->x1C = 0;
        if (net_request_check_timeout_pal(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c->x0 = 0;
    channels[0xE4] = 0;
    if (ok != 0 && *(s32 *)(channels + 0xE8) != 0) {
        c->x10 = 0x50;
        if (c->x14 == 0) {
            c->x14 = 0x50;
        }
        ok = 0;
    }
    return ok;
}
