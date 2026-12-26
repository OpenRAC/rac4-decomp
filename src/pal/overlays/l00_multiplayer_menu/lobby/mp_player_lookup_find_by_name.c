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

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    u8 pad2C[4];
    char x30[0x20];
} Req;

extern u16 mp_player_lookup_message_header[];
extern u8 D_0015D318[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_39(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
void text_to_utf8_n_mp_pal(char *, char *, s32);

/* Looks up a player by name and waits for the reply. Returns the result block at +0x150, or NULL
   after recording error 0x47 or 0x48. */
u8 *mp_player_lookup_find_by_name(u8 *lookup, char *player_name) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;
    u8 *ret;

    c = mp_session_pal;
    name = c->x64;
    r.x0 = mp_player_lookup_message_header[0];
    libc_strcpy(r.x15, name);
    r.x28 = 1;
    text_to_utf8_n_mp_pal(r.x30, player_name, 0x20);
    lookup[0x14C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_39(&r, D_0015D318, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (lookup[0x14C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x48;
            if (c->x14 == 0) {
                c->x14 = 0x48;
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
    lookup[0x14C] = 0;
    ret = NULL;
    if (ok != 0) {
        v = *(s32 *)(lookup + 0x168);
        if (v == -0x3DD) {
            v = 0x47;
        } else if (v != 0) {
            v = 0x48;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        ret = ok ? lookup + 0x150 : NULL;
    }
    return ret;
}
