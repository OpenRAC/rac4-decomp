/* C adapted from OpenRAC/rac3-decomp func_L39_006DC7C8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u16 f00;
    char _p02[0x18 - 0x02];
    s32 f18;
    char _p1C[0x20 - 0x1C];
} Loc;

typedef struct {
    char _p0[0x28];
    s32 f28;
    s32 f2C;
    char _p30[0x800 - 0x30];
} Buf;

typedef struct {
    u8 f0;
    char _p1[0x8 - 0x1];
    s32 f8;
    char _pC[0x10 - 0xC];
    s32 f10;
    s32 f14;
    char _p18[0x1C - 0x18];
    u8 f1C;
} G;

typedef struct {
    char _p0[0x98];
    u8 f98[0x118 - 0x98];
    s32 f118;
    u8 f11C;
    u8 f11D;
    u8 f11E;
    u8 f11F;
    u8 f120;
    u8 f121;
    char _p122[0x13C - 0x122];
    s32 f13C;
    char _p140[0x174 - 0x140];
    u8 f174;
} S;

typedef struct {
    char _p0[0x2C4];
    s32 f2C4;
} P;

extern G *D_L00_002234A4;
extern u16 mp_session_message_header_l00[];
extern char mp_session_path_format[];
extern P online_session_state_pal;
extern u8 language_setting[];
extern char D_0015D458[];
extern char D_0015D710[];
extern s32 mp_session_connect_world_server(S *, s32, s32);
extern s32 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_4_27(Loc *, void *, s32);
extern s32 net_send_request_1_a3(void *, void *, s32);
extern void net_set_last_result_pal(s32);
extern s32 net_get_last_result(void);
extern void net_run_wait_update_callback_pal(void);
extern s32 net_request_check_timeout_pal(G *, s32);
extern s32 mp_session_fetch_key(S *);
extern s32 libc_sprintf(void *, char *, ...);
extern s32 func_00146D10(void);
extern s32 net_lobby_set_connected(void *, void *, s32);
extern void *libc_memset(void *, s32, s32);
extern void mp_session_disconnect(S *);

static __inline__ void fail(G *g, s32 code) {
    g->f10 = code;
    if (g->f14 == 0) {
        g->f14 = code;
    }
}

s32 mp_session_lookup_and_join(S *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Loc loc;
    Buf buf;
    G *g;
    s32 r;

    arg0->f11C = arg1;
    g = D_L00_002234A4;
    if (mp_session_connect_world_server(arg0, arg2, arg3) == 0) {
        return 0;
    }
    loc.f00 = mp_session_message_header_l00[0];
    loc.f18 = 1;
    arg0->f121 = 1;
    g->f0 = 1;
    g->f8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_4_27(&loc, D_0015D458, 0));
    r = 1;
    while (arg0->f121 != 0) {
        if (net_get_last_result() != 0 || online_session_state_pal.f2C4 != 0) {
            fail(g, 0x55);
            r = 0;
            break;
        }
        g->f1C = 1;
        net_run_wait_update_callback_pal();
        g->f1C = 0;
        if (net_request_check_timeout_pal(g, 1) == 0) {
            r = 0;
            break;
        }
    }
    g->f0 = 0;
    arg0->f121 = 0;
    if (r != 0) {
        if (arg0->f13C != 0) {
            fail(g, 0x55);
            r = 0;
        }
    }
    if (r != 0) {
        r = mp_session_fetch_key(arg0);
        if (r != 0) {
            libc_sprintf(&buf, mp_session_path_format, arg0->f118);
            if (net_lobby_set_connected(arg0->f98, &buf, func_00146D10()) != 0) {
                fail(g, 6);
                r = 0;
            }
            if (r != 0) {
                libc_memset(&buf, 0, 0x30);
                buf.f28 = 2;
                switch (language_setting[0]) {
                case 0:
                    buf.f2C = 2;
                    break;
                case 1:
                    buf.f2C = 2;
                    break;
                case 2:
                    buf.f2C = 8;
                    break;
                case 3:
                    buf.f2C = 7;
                    break;
                case 4:
                    buf.f2C = 6;
                    break;
                case 5:
                    buf.f2C = 5;
                    break;
                }
                arg0->f174 = 1;
                g->f0 = 1;
                g->f8 = func_0012FEB0(timer_get_ticks(), 0x24000);
                net_set_last_result_pal(net_send_request_1_a3(&buf, D_0015D710, 0));
                while (arg0->f174 != 0) {
                    if (net_get_last_result() != 0 || online_session_state_pal.f2C4 != 0) {
                        fail(g, 0x5C);
                        r = 0;
                        break;
                    }
                    g->f1C = 1;
                    net_run_wait_update_callback_pal();
                    g->f1C = 0;
                    if (net_request_check_timeout_pal(g, 1) == 0) {
                        r = 0;
                        break;
                    }
                }
                g->f0 = 0;
                arg0->f174 = 0;
            }
        }
    }
    if (r == 0 && arg0->f11E != 0) {
        mp_session_disconnect(arg0);
    }
    return r;
}
