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

extern u16 D_002218F8[];
extern u8 D_0015D738[];

s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_f1(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Asks for a ladder position described by three values and waits for the reply. Returns the
   result block at +0x38 of the ladder, or NULL on failure (error 0x66). */
u8 *func_L00_00777220(u8 *ladder, s32 arg1, s32 arg2, s32 arg3) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;

    r.x0 = D_002218F8[0];
    r.x18 = arg1;
    r.x1C = arg2;
    r.x20 = arg3;
    c = D_002234A4;
    ladder[0x14] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_f1(&r, D_0015D738, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (ladder[0x14] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x66;
            if (c->x14 == 0) {
                c->x14 = 0x66;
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
    ladder[0x14] = 0;
    c->x0 = 0;
    if (ok != 0 && *(s32 *)(ladder + 0x50) != 0) {
        ok = 0;
    }
    return ok ? ladder + 0x38 : NULL;
}
