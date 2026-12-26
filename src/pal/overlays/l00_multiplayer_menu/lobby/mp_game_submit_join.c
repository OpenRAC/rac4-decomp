#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Profile {
    u8 pad0[0x128];
    s32 x128;
    u8 pad12C[0x198];
    s32 x2C4;
} Profile;

extern Profile online_session_state_pal;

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
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    u8 pad2C[4];
    char x30[0x20];
    s32 x50;
    u8 pad54[0x70];
} Req;

extern u16 mp_game_request_header[];
extern u8 D_0015D138[];
extern s32 online_session_state_short[];

void *libc_memset(void *, s32, unsigned int);
char *libc_strcpy(void *, void *);
s32 libc_strlen(char *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_f3(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

// Sends a request built from arg1, an optional string and arg3, and waits for
// its reply, giving up on an error or a timeout. Maps two reply codes to
// errors. Returns 1 on success, 0 otherwise.
s32 mp_game_submit_join(u8 *st, s32 arg1, char *str, s32 arg3) {
    Req r;
    Ctx *c;
    s32 ok;
    s32 v;

    c = mp_session_pal;
    libc_memset(&r, 0, 0xC4);
    ok = 1;
    r.x0 = mp_game_request_header[0];
    libc_strcpy(r.x15, c->x64);
    r.x28 = arg1;
    if (str != 0) {
        text_to_utf8_n_mp_pal(r.x30, str, libc_strlen(str));
    } else {
        r.x30[0] = 0;
    }
    r.x50 = arg3;
    st[2] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_f3(&r, D_0015D138, 0));
    while (st[2] != 0) {
        if (net_get_last_result() != 0 || online_session_state_pal.x2C4 != 0) {
            c->x10 = 0x30;
            if (c->x14 == 0) {
                c->x14 = 0x30;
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
    st[2] = 0;
    v = *(s32 *)(st + 0x40);
    if (v == -0x3D2) {
        c->x10 = 0xA;
        if (c->x14 == 0) {
            c->x14 = 0xA;
        }
        ok = 0;
    } else if (v == -0x3B4) {
        online_session_state_short[0] = 2;
        ok = 0;
    }
    return ok;
}
