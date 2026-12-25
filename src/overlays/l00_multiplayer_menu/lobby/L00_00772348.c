#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    u8 pad1C[4];
} Type1;

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
} Type2;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015D778(void);
extern s32 net_send_request_1_d8(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 D_00221838[];
extern Type2 *mp_session;
extern u8 D_172160[];

/* Starts a menu request, polls it to completion, and returns its result on success. */
s32 func_L00_00772348(u8 *arg0, s32 arg1) {
    Type1 sp;
    Type2 *ctx;
    u8 *state;
    s32 ok;

    sp.f0 = D_00221838[0];
    sp.f18 = arg1;
    ctx = mp_session;
    arg0[0x15] = 1;
    ctx->f0 = 1;
    ctx->f8 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_d8((u8 *)&sp, (s32)func_0015D778, 0));
    state = D_172160;
    ok = 1;
    while (arg0[0x15] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            ctx->f10 = 0x66;
            if (ctx->f14 == 0) {
                ctx->f14 = 0x66;
            }
            ok = 0;
            break;
        }
        ctx->f1C = 1;
        func_0015A050();
        ctx->f1C = 0;
        if (net_request_check_timeout((u8 *)ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    arg0[0x15] = 0;
    ctx->f0 = 0;
    if (ok != 0 && *(s32 *)(arg0 + 0x30) != 0) {
        ok = 0;
    }
    return ok ? *(s32 *)(arg0 + 0x34) : 0;
}
