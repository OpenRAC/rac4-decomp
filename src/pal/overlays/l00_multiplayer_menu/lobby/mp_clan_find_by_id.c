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
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
} Req;

#include "pal/l00_request_template.h"
extern u8 D_0015CD00[];

char *libc_strcpy(char *, char *);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 lobby_send_request_58(void *, void *, s32);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Looks up a clan by id for a player and waits for the reply. Returns the record at clan+0x240,
   or NULL on failure. */
u8 *mp_clan_find_by_id(u8 *clan, s32 player_id, s32 clan_id) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    char *name;

    c = mp_session_pal;
    name = c->x64;
    r.x0 = mp_clan_request_header[0];
    libc_strcpy(r.x15, name);
    r.x28 = player_id;
    r.x2C = clan_id;
    clan[0x23C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_58(&r, D_0015CD00, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (clan[0x23C] != 0) {
        if (net_set_last_result_pal() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x27;
            if (c->x14 == 0) {
                c->x14 = 0x27;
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
    clan[0x23C] = 0;
    if (ok != 0 && *(s32 *)(clan + 0x258) != 0) {
        c->x10 = 0x27;
        if (c->x14 == 0) {
            c->x14 = 0x27;
        }
        ok = 0;
    }
    return ok ? clan + 0x240 : NULL;
}
