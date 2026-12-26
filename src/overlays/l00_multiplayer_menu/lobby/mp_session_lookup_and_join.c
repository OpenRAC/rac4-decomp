#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} MpSessionNetState;

typedef struct {
    u16 header;
    u8 pad2[0x16];
    s32 f18;
} MpSessionLookupRequest;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
} MpSessionJoinRequest;

extern void *libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_00146D10(void);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_lobby_set_connected();
extern s32 net_send_request_4_27(void *r, s32 b, s32 c);
extern s32 func_1ED7CA8(void *r, s32 b, s32 c);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern s32 mp_session_fetch_key(s8 *arg0);
extern s32 mp_session_connect_world_server(u8 *st, char *name, s32 id);
extern s32 mp_session_disconnect(void *arg0);
extern void net_forward_session_lookup_reply(void);
extern void net_forward_session_join_reply(void);

extern u16 mp_session_message_header[];
extern u16 mp_session_path_format[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern u8 language_setting[];

// Look the named session up, resolve its address and join it, pumping the menu while each request runs.
s32 mp_session_lookup_and_join(u8 *st, u8 flag, char *name, s32 id) {
    MpSessionLookupRequest query;
    union {
        char path[0x800];
        MpSessionJoinRequest join;
    } buf;
    u8 *g;
    u8 *tbl;
    s32 ok;

    st[0x11C] = flag;
    g = (u8 *)mp_session;
    if (mp_session_connect_world_server(st, name, id) == 0) {
        return 0;
    }
    query.header = mp_session_message_header[0];
    query.f18 = 1;
    st[0x121] = 1;
    g[0] = 1;
    *(s32 *)(g + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_27(&query, (s32)net_forward_session_lookup_reply, 0));
    ok = 1;
    tbl = online_session_state_short;
    while (st[0x121] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(g + 0x10) = 0x55;
            if (*(s32 *)(g + 0x14) == 0) {
                *(s32 *)(g + 0x14) = 0x55;
            }
            ok = 0;
            break;
        }
        g[0x1C] = 1;
        net_run_wait_update_callback();
        g[0x1C] = 0;
        if (net_request_check_timeout(g, 1) == 0) {
            ok = 0;
            break;
        }
    }
    g[0] = 0;
    st[0x121] = 0;
    if (ok != 0 && *(s32 *)(st + 0x13C) != 0) {
        *(s32 *)(g + 0x10) = 0x55;
        if (*(s32 *)(g + 0x14) == 0) {
            *(s32 *)(g + 0x14) = 0x55;
        }
        ok = 0;
    }
    if (ok != 0) {
        ok = mp_session_fetch_key((s8 *)st);
        if (ok != 0) {
            libc_sprintf((s8 *)buf.path, (s8 *)mp_session_path_format, *(s32 *)(st + 0x118));
            if (net_lobby_set_connected(st + 0x98, buf.path, func_00146D10()) != 0) {
                *(s32 *)(g + 0x10) = 6;
                if (*(s32 *)(g + 0x14) == 0) {
                    *(s32 *)(g + 0x14) = 6;
                }
                ok = 0;
            }
            if (ok != 0) {
                libc_memset(&buf.join, 0, 0x30);
                buf.join.f28 = 2;
                switch (language_setting[0]) {
                case 0:
                    buf.join.f2C = 1;
                    break;
                case 2:
                    buf.join.f2C = 8;
                    break;
                case 3:
                    buf.join.f2C = 7;
                    break;
                case 4:
                    buf.join.f2C = 6;
                    break;
                case 5:
                    buf.join.f2C = 5;
                    break;
                }
                st[0x174] = 1;
                g[0] = 1;
                *(s32 *)(g + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
                net_set_last_result(func_1ED7CA8(&buf.join, (s32)net_forward_session_join_reply, 0));
                while (st[0x174] != 0) {
                    if (net_get_last_result() != 0 || ((MpSessionNetState *)online_session_state_short)->f2C4 != 0) {
                        *(s32 *)(g + 0x10) = 0x5C;
                        if (*(s32 *)(g + 0x14) == 0) {
                            *(s32 *)(g + 0x14) = 0x5C;
                        }
                        ok = 0;
                        break;
                    }
                    g[0x1C] = 1;
                    net_run_wait_update_callback();
                    g[0x1C] = 0;
                    if (net_request_check_timeout(g, 1) == 0) {
                        ok = 0;
                        break;
                    }
                }
                g[0] = 0;
                st[0x174] = 0;
            }
        }
    }
    if (ok == 0 && st[0x11E] != 0) {
        mp_session_disconnect(st);
    }
    return ok;
}
