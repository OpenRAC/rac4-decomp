#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u8 b[0x18]; } Block;

typedef struct Profile {
    u8 pad0[8];
    s32 x8;
    u8 padC[8];
    s32 x14;
    u8 pad18[0x14];
    u16 x2C;
    u8 pad2E[2];
    u16 x30;
    u8 pad32[0xCC];
    char xFE[0x46];
    char x144[0x20];
    u8 x164[0x18];
    u8 pad17C[0xDC];
    s32 x258;
    u8 pad25C[0x68];
    s32 x2C4;
    u8 pad2C8[0x36C];
    u8 x634;
    u8 pad635[0x1C3];
    u8 x7F8;
} Profile;

extern Profile online_session_state_pal;

typedef struct Ctx {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error_code;
    s32 first_error_code;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x17];
    s32 *x34;
} Ctx;

typedef struct Req {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    Block x10;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    char x30[0x10];
    char x40[0x10];
    char x50[4];
    u8 x54;
} Req;

extern char mp_game_join_name_format[];
extern char mp_game_join_long_name_format[];
extern s32 net_join_request_message_type;

char *libc_strcpy(void *, void *);
u32 libc_strlen(const char *);
s32 libc_sprintf(char *, const char *, ...);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 dme_send_app(s32, s32, s32, s32, s32, void *);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Sends the player's record (ids, two values, name, clan tag and settings) over the network,
   probably to the game host as a join request, and waits for the reply. Returns 0 when the
   connection is lost or the wait is canceled. */
s32 mp_game_send_join_request(u8 *st, s32 arg1, s32 arg2) {
    Req r;
    Ctx *c = mp_session_pal;
    s32 ok = 1;

    r.x4 = *c->x34;
    r.x0 = online_session_state_pal.x14;
    r.x2A = r.x28 = online_session_state_pal.x2C;
    r.x2E = r.x2C = online_session_state_pal.x30;
    r.xC = arg1;
    r.x8 = arg2;
    libc_strcpy(r.x30, online_session_state_pal.xFE);
    libc_strcpy(r.x50, online_session_state_pal.x144);
    r.x54 = 0;
    if (libc_strlen(online_session_state_pal.xFE) < 10) {
        libc_sprintf(r.x40, mp_game_join_name_format, online_session_state_pal.xFE, 2);
    } else {
        libc_sprintf(r.x40, mp_game_join_long_name_format, online_session_state_pal.xFE, 2);
    }
    r.x10 = *(Block *)online_session_state_pal.x164;
    online_session_state_pal.x634 = 1;
    if (online_session_state_pal.x258 == 0) {
        dme_send_app(online_session_state_pal.x7F8 | 0x50, online_session_state_pal.x8, -1, net_join_request_message_type, 0x58, &r);
    }
    c->busy = 1;
    c->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    while (online_session_state_pal.x634 != 0) {
        if (net_get_last_result() != 0 || online_session_state_pal.x2C4 != 0) {
            c->error_code = 0x30;
            if (c->first_error_code == 0) {
                c->first_error_code = 0x30;
            }
            ok = 0;
            break;
        } else {
            c->in_wait_update = 1;
            net_run_wait_update_callback_pal();
            c->in_wait_update = 0;
            if (net_request_check_timeout_pal(c, 1) == 0) {
                ok = 0;
                break;
            }
        }
    }
    c->busy = 0;
    online_session_state_pal.x634 = 0;
    return ok;
}
