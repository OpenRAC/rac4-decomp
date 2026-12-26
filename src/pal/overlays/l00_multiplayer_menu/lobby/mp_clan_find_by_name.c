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
    char x2C[0x20];
    u8 pad4C[4];
} Req;

extern u16 mp_clan_request_header_full[];
extern u8 D_0015CCD8[];

char *libc_strcpy(char *, char *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 lobby_send_request_5a(u8 *obj, s32 arg1, s32 arg2);
s32 func_00146D10(void);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Looks a clan up by name and waits for the reply. Returns the record at clan+0xF4, or NULL on
   failure or when the player has no clan. */
u8 *mp_clan_find_by_name(u8 *clan, char *clan_name) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    char *name;

    c = mp_session_pal;
    name = c->x64;
    if (*(s32 *)clan == -1) {
        return NULL;
    }
    r.x0 = mp_clan_request_header_full[0];
    libc_strcpy(r.x15, name);
    r.x28 = func_00146D10();
    text_to_utf8_n_mp_pal(r.x2C, clan_name, 0x20);
    clan[0xF0] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(lobby_send_request_5a((u8 *)&r, (s32)D_0015CCD8, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (clan[0xF0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x26;
            if (c->x14 == 0) {
                c->x14 = 0x26;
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
    clan[0xF0] = 0;
    if (ok != 0 && *(s32 *)(clan + 0x10C) != 0) {
        c->x10 = 0x26;
        if (c->x14 == 0) {
            c->x14 = 0x26;
        }
        ok = 0;
    }
    return ok ? clan + 0xF4 : NULL;
}
