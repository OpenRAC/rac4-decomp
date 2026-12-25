#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "pal/l00_request_header.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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
    u8 pad2C[0x4];
} Req;

extern u8 D_0015D0E8[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_4_35(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Requests the information of game game_id and waits for the reply. Returns the 0x284-byte offset
   block of the game object, or 0 after recording an error. */
u8 *func_L00_00774558(u8 *game, s32 game_id) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = D_002234A4;
    game[3] = 0;
    r.x0 = D_L00_002218C8[0];
    libc_strcpy(r.x15, c->x64);
    r.x28 = game_id;
    game[0x10] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_4_35(&r, D_0015D0E8, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (game[0x10] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x38;
            if (c->x14 == 0) {
                c->x14 = 0x38;
            }
            ok = 0;
        }
        c->x1C = 1;
        func_0015A080();
        c->x1C = 0;
        if (func_L00_00779A28(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c->x0 = 0;
    game[0x10] = 0;
    if (ok != 0) {
        v = *(s32 *)(game + 0x29C);
        if (v == -0x3DF || v == -0x3D1) {
            v = 0x3F;
        } else if (v != 0) {
            v = 0x38;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:;
    }
    return ok ? game + 0x284 : NULL;
}
