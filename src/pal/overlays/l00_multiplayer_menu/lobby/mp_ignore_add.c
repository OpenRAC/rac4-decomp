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
    u8 pad1D[0x47];
    char *x64;
} Ctx;

typedef struct MpIgnoreAddRequest {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 account_id;
    u8 pad2C[4];
} MpIgnoreAddRequest;

extern u16 mp_ignore_message_header[];
extern u8 mp_ignore_add_callback[];

char *libc_strcpy(void *, void *);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_c2(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_ignore_wait_request(u8 *st);
s32 mp_ignore_request(u8 *st);

/* Asks the server to add account id to the ignore list, waits for the reply, then refreshes the
   list. Returns 0 on failure and records error 0x42. */
s32 mp_ignore_add(u8 *ignore, s32 account_id) {
    MpIgnoreAddRequest r;
    char *n;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = mp_session_pal;
    n = c->x64;
    r.header = mp_ignore_message_header[0];
    libc_strcpy(r.session_key, n);
    r.account_id = account_id;
    ignore[0x1C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_c2(&r, mp_ignore_add_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (ignore[0x1C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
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
    ignore[0x1C] = 0;
    if (ok != 0) {
        v = *(s32 *)(ignore + 0x20);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
            }
        }
        if (ok != 0) {
            ok = mp_ignore_wait_request(ignore);
            if (ok != 0) {
                ok = mp_ignore_request(ignore);
            }
        }
    }
    return ok;
}
