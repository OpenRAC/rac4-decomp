#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct Ctx {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    u8 pad18[0x4C];
    char *x64;
} Ctx;

typedef struct Req {
    u8 pad0[0x14];
    s32 x14;
    u8 pad18[0x8];
} Req;

extern void net_leave_game(void);
extern void net_set_game_creator(s32);
extern void net_game_set_world_id(s32);
extern char *libc_strcpy(char *, char *);
extern s32 net_send_request_1_49(void *);
extern void net_set_last_result_pal(s32);
extern s32 net_get_last_result(void);
extern s32 D_00172304[];

// menu request
s32 mp_game_leave(u8 *state) {
    Req req;
    Ctx *c;
    char *id;
    s32 ok;

    ok = 1;
    c = mp_session_pal;
    id = c->x64;
    net_leave_game();
    net_set_game_creator(0);
    net_game_set_world_id(-1);
    D_00172304[0] = -1;
    libc_strcpy((char *)&req, id);
    req.x14 = 2;
    net_set_last_result_pal(net_send_request_1_49(&req));
    if (net_get_last_result() != 0) {
        c->x10 = 4;
        if (c->x14 == 0) {
            c->x14 = 4;
        }
        ok = 0;
    }
    req.x14 = 1;
    net_set_last_result_pal(net_send_request_1_49(&req));
    if (net_get_last_result() != 0) {
        c->x10 = 4;
        if (c->x14 == 0) {
            c->x14 = 4;
        }
        ok = 0;
    }
    return ok;
}
