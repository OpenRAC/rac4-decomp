#include "request_status.h"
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

typedef struct Req {
    u16 message_id;
    u8 pad2[0x13];
    char x15[0x13];
    s32 target_clan_id;
    char message[0xC8];
} Req;

#include "pal/l00_request_template.h"
extern u8 mp_clan_send_challenge_callback[];

void libc_strcpy(void *, void *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_6a(void *, void *, s32);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_clan_request_challenges(u8 *p, s32 a, s32 b);

/* Sends a challenge with its message to another clan, waits for the reply and requests the
   challenge list again. Returns 0 on failure. */
s32 mp_clan_send_challenge(u8 *clan, s32 target_clan_id, char *message) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    c = mp_session_pal;
    name = c->x64;
    r.message_id = mp_clan_request_header[0];
    libc_strcpy(r.x15, name);
    r.target_clan_id = target_clan_id;
    text_to_utf8_n_mp_pal(r.message, message, 0xC8);
    clan[0x90] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_6a(&r, mp_clan_send_challenge_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (clan[0x90] != 0) {
        if (net_set_last_result_pal() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x20;
            if (c->x14 == 0) {
                c->x14 = 0x20;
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
    clan[0x90] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x94);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x20;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        if (ok != 0 && clan[0x4F8] != 0 && clan[0x500] == 0) {
            ok = mp_clan_request_challenges(clan, clan[0x4F0], *(s32 *)(clan + 0x4F4));
        }
    }
    return ok;
}
