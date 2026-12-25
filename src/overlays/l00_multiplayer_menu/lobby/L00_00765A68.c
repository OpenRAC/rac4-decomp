#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u8 f0;
    u8 pad01[7];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x47];
    char *f64;
} Type1;

typedef struct {
    u16 words[5];
} Type2;

typedef struct {
    u16 f00;
    u8 pad02[0x13];
    char f15[0x11];
    Type2 f26;
    u8 pad30[0x116];
} Type3;

extern u16 mp_account_message_id[];
extern Type2 D_002217C0;
extern void *mp_session;
extern u8 D_172160[];

extern void libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void func_0015CC00(void);
extern s32 net_send_request_1_19(u8 *, s32, s32);
extern s32 net_request_check_timeout(u8 *, s32);

/* Starts a menu request, polls for completion, and updates the shared status. */
s32 func_L00_00765A68(u8 *arg0)
{
    Type3 req;
    Type1 *state;
    u8 *profile;
    s32 ok;

    state = mp_session;
    libc_memset(&req, 0, sizeof(req));
    req.f00 = mp_account_message_id[0];
    libc_strcpy(req.f15, state->f64);
    req.f26 = D_002217C0;
    arg0[0x2C] = 1;
    state->f0 = 1;
    state->f08 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_19((u8 *)&req, (s32)func_0015CC00, 0));
    profile = D_172160;
    ok = 1;

    while (arg0[0x2C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            state->f10 = 9;
            if (state->f14 == 0) {
                state->f14 = 9;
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
    arg0[0x2C] = 0;
    if (ok != 0) {
        if (*(s32 *)(arg0 + 0x68) != 0) {
            state->f10 = 9;
            if (state->f14 == 0) {
                state->f14 = 9;
            }
            ok = 0;
        }
    }
    if (ok != 0) {
        state->f10 = 0;
        state->f14 = 0;
    }
    return ok;
}
