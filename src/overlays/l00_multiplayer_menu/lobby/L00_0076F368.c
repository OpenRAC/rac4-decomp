#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/net.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015D1C8(void);
extern s32 net_send_request_4_35(u8 *obj, s32 arg1, s32 arg2);
extern s32 D_00172284[];
extern u16 D_00221808[];
extern s32 mp_session;

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[0x4C];
    char *f64;
} Type1;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    u8 pad2C[4];
} Type2;

/* Submits a menu request, records both timestamps, and reports dispatch success. */
s32 func_L00_0076F368(u8 *arg0) {
    Type2 req;
    Type1 *p;
    s32 result;

    req.f0 = D_00221808[0];
    result = 1;
    p = (Type1 *)mp_session;
    libc_strcpy(req.f15, p->f64);
    req.f28 = D_00172284[0];
    arg0[4] = 1;
    *(s32 *)(arg0 + 0xC) = func_0012FEB0(timer_get_ticks(), 0x24000);
    p->f0 = 1;
    p->f8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_35((u8 *)&req, (s32)func_0015D1C8, 0));
    if (net_get_last_result() != 0) {
        p->f10 = 0x38;
        if (p->f14 == 0) {
            p->f14 = 0x38;
        }
        result = 0;
    }
    p->f0 = 0;
    return result;
}
