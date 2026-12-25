#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
} Type1;

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    u8 pad1C[4];
} Type2;

extern u16 D_00221828[];
extern s32 mp_session;
extern u8 D_172160[];
extern void func_0015D150(void);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_31(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);

/* Starts a menu request, polls for completion, and records an error code on failure. */
s32 func_L00_007705C0(u8 *arg0, s32 arg1) {
    Type2 request;
    Type1 *state;
    u8 *profile;
    s32 ok;
    s32 result;

    request.f0 = D_00221828[0];
    request.f18 = arg1;
    state = (Type1 *)mp_session;
    arg0[0xC] = 1;
    state->f0 = 1;
    state->f8 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_31((u8 *)&request, (s32)func_0015D150, 0));
    profile = D_172160;
    ok = 1;
    while (arg0[0xC] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            state->f10 = 0x41;
            if (state->f14 == 0) {
                state->f14 = 0x41;
            }
            ok = 0;
            break;
        }
        state->f1C = 1;
        func_0015A050();
        state->f1C = 0;
        if (net_request_check_timeout((u8 *)state, 1) == 0) {
            ok = 0;
            break;
        }
    }
    state->f0 = 0;
    arg0[0xC] = 0;
    if (ok != 0) {
        result = *(s32 *)(arg0 + 0x10);
        if (result != -0x3D4 && result != 0) {
            state->f10 = 0x51;
            if (state->f14 == 0) {
                state->f14 = 0x51;
            }
            ok = 0;
        }
    }
    return ok;
}
