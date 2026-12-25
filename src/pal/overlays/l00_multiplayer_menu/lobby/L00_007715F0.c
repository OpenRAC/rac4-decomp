#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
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
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x16];
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 pad24[0xC];
} Req;

extern u16 D_002218A0[];
extern u8 D_0015CFA8[];

s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_d4(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Requests one ladder value of the clan and waits for the reply. Returns the record at
   clan+0x3AC, or NULL on failure or when there is no clan. */
u8 *func_L00_007715F0(s32 *clan, s32 stat_id, s32 mode) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    u8 *res;

    c = D_002234A4;
    if (clan[0] == -1) {
        return NULL;
    }
    r.x0 = D_002218A0[0];
    r.x18 = clan[0];
    r.x1C = stat_id;
    r.x20 = mode;
    ((u8 *)clan)[0x3A8] = 1;
    c->x0 = 1;
    ok = 1;
    res = (u8 *)clan + 0x3AC;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_d4(&r, D_0015CFA8, 0));
    g = (u8 *)&D_001721E0;
    while (((u8 *)clan)[0x3A8] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x25;
            if (c->x14 == 0) {
                c->x14 = 0x25;
            }
            ok = 0;
            break;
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
    ((u8 *)clan)[0x3A8] = 0;
    if (ok != 0 && clan[0xF3] != 0) {
        c->x10 = 0x25;
        if (c->x14 == 0) {
            c->x14 = 0x25;
        }
        ok = 0;
    }
    return ok ? res : NULL;
}
